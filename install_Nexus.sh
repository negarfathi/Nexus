#!/bin/bash

set -Eeuo pipefail

root_directory="$(cd "$(dirname "$0")" && pwd)"

nexus_directory="$root_directory"
build_directory="$nexus_directory/cmake-build"
nexus_binary="$build_directory/Nexus"
venv_directory="$nexus_directory/.venv"
models_directory="$nexus_directory/models"

vllm_version="0.28.0"
vllm_wheel="https://github.com/vllm-project/vllm/releases/download/v0.28.0/vllm-0.28.0%2Bcu129-cp38-abi3-manylinux_2_28_x86_64.whl"
pytorch_index="https://download.pytorch.org/whl/cu129"

gpt_oss_repo="openai/gpt-oss-20b"
qwen_repo="Qwen/Qwen3-8B"
codellama_repo="codellama/CodeLlama-7b-Instruct-hf"

gpt_oss_directory="$models_directory/gpt-oss-20b"
qwen_directory="$models_directory/qwen3-8b"
codellama_directory="$models_directory/codellama-7b-instruct"

gpt_oss_120b_repo="openai/gpt-oss-120b"
qwen_32b_repo="Qwen/Qwen3-32B"
llama_70b_repo="meta-llama/Llama-3.3-70B-Instruct"
gpt_oss_120b_directory="$models_directory/gpt-oss-120b"
qwen_32b_directory="$models_directory/qwen3-32b"
llama_70b_directory="$models_directory/llama-3.3-70b-instruct"

all_models=(gpt-oss-20b gpt-oss-120b qwen3-8b qwen3-32b codellama-7b-instruct llama-3.3-70b-instruct)

usage() {
    echo "Usage: bash install_Nexus.sh [--models-only] [--models MODEL ... | none | all]"
    echo "Install Nexus dependencies; download only the selected models. none = API-only (no GPU runtime)."
    echo "  --models none   Skip model downloads."
    echo "  --models all    Download all six local models (commercial API models need no download)."
    echo "  --help          Show this help."
    echo "NEXUS_PLATFORM=auto|linux|swan (default: auto); NEXUS_REBUILD=1 for a clean build."
    echo "On Swan, run the installer in a compute allocation, not on a login node."
    echo "  --models-only   Download models without reinstalling Nexus. Specify --models explicitly."
    echo "Without arguments, install Nexus without downloading models."
    printf '  %s\n' "${all_models[@]}"
}

if [[ "${1:-}" == --help || "${1:-}" == -h ]]; then
    usage
    exit 0
fi
models_only=0
if [[ "${1:-}" == --models-only ]]; then
    models_only=1
    shift
fi
selected_models=()
if (( $# == 0 )); then
    if (( models_only )); then
        echo "--models-only requires --models." >&2
        usage >&2
        exit 1
    fi
else
    if [[ "$1" != --models || $# -lt 2 ]]; then
        echo "Expected --models followed by none, all, or model names." >&2
        usage >&2
        exit 1
    fi
    shift
    if (( $# == 1 )) && [[ "$1" == none ]]; then
        selected_models=()
    elif (( $# == 1 )) && [[ "$1" == all ]]; then
        selected_models=("${all_models[@]}")
    else
        for model in "$@"; do
            case "$model" in
                gpt-oss-20b|gpt-oss-120b|qwen3-8b|qwen3-32b|codellama-7b-instruct|llama-3.3-70b-instruct) ;;
                *) echo "Unsupported local model: $model (use lowercase model names; none/all must be used alone)." >&2; exit 1 ;;
            esac
            for selected in "${selected_models[@]}"; do
                if [[ "$selected" == "$model" ]]; then
                    echo "Duplicate model: $model" >&2
                    exit 1
                fi
            done
            selected_models+=("$model")
        done
    fi
fi

info() {
    echo
    echo "============================================================"
    echo "$*"
    echo "============================================================"
}

die() {
    echo "ERROR: $*" >&2
    exit 1
}

# Keep the full installer output in a private, per-invocation log.
# Steps run in the current shell (conda/venv activation must persist).
start_install_log() {
    local kind="$1"
    mkdir -p "$root_directory/.install_logs"
    install_log="$(mktemp "$root_directory/.install_logs/${kind}-XXXXXXXX.log")"
    printf 'Log: %s\n' "$install_log"
    trap install_exit EXIT
}
install_exit() {
    local rc=$?
    if (( rc != 0 )); then
        printf '\n[FAILED] Installation stopped (exit %s). Log: %s\n' "$rc" "$install_log" >&2
        tail -n 15 "$install_log" >&2 || true
    fi
}
run_step() {
    local label="$1"; shift
    printf '%s ...\n' "$label"
    printf '\n=== %s ===\n' "$label" >> "$install_log"
    local offset
    offset="$(wc -c < "$install_log")"
    # Do not put the command in an if/|| expression: that disables errexit
    # for nested shell functions. Failed steps must stop the installer.
    "$@" >> "$install_log" 2>&1
    printf '[OK] %s\n' "$label"
    # Summarize important diagnostics without flooding the console.
    tail -c +"$((offset+1))" "$install_log" | awk '
        /(^|[[:space:]])(WARNING:|ERROR:|CMake Warning|warning:)/ {
            count++; if(count<=2) print
        }
        END {if(count>2) printf "%d more diagnostics in the installation log.\n", count-2}
    '
}

# Only Swan uses this site-specific dependency profile. Other Linux systems
# retain the normal apt/preinstalled-dependency path.
prepare_platform() {
    local platform="${NEXUS_PLATFORM:-auto}"
    if [[ "$platform" == auto ]]; then
        case "$(hostname -s).$(hostname -d 2>/dev/null || true)" in
            *.swan|*.swan.*) platform=swan ;;
            *) platform=linux ;;
        esac
        # Some Swan nodes report only a short hostname.
        if [[ "${SLURM_CLUSTER_NAME:-}" == swan ]]; then platform=swan; fi
    fi
    case "$platform" in
        linux) ;;
        swan)
            [[ -n "${SLURM_JOB_ID:-}" ]] || die "Use a Swan CPU or GPU compute allocation for installation."
            : "${WORK:?Swan WORK is not set}" "${NRDSTOR:?Swan NRDSTOR is not set}"
            set +u
            if ! type module >/dev/null 2>&1; then
                for init in /etc/profile.d/modules.sh /etc/profile.d/lmod.sh; do
                    if [[ -r "$init" ]]; then source "$init"; break; fi
                done
            fi
            type module >/dev/null 2>&1 || die "Swan module command unavailable. Start a login shell."
            module load anaconda/25.3
            module load compiler/clang/18
            local env_dir="${NEXUS_SWAN_CONDA_ENV:-$NRDSTOR/nexus-deps}"
            export CONDA_PKGS_DIRS="${CONDA_PKGS_DIRS:-$NRDSTOR/conda-pkgs}"
            mkdir -p "$CONDA_PKGS_DIRS"
            if [[ ! -f "$env_dir/conda-meta/history" ]]; then
                conda create -y -p "$env_dir" --override-channels -c conda-forge \
                    python=3.12 uv ninja nlohmann_json libcurl 'cmake>=4.0'
            fi
            source "$(conda info --base)/etc/profile.d/conda.sh"
            conda activate "$env_dir"
            set -u
            export CC="$(command -v clang)" CXX="$(command -v clang++)"
            local gcc_root="${NEXUS_SWAN_GCC_ROOT:-/util/comp/gcc/14}"
            [[ -d "$gcc_root" ]] || die "GCC toolchain missing: $gcc_root (set NEXUS_SWAN_GCC_ROOT)."
            export CXXFLAGS="--gcc-toolchain=$gcc_root ${CXXFLAGS:-}"
            export CMAKE_PREFIX_PATH="$(llvm-config --prefix):$CONDA_PREFIX${CMAKE_PREFIX_PATH:+:$CMAKE_PREFIX_PATH}"
            export LDFLAGS="-L$CONDA_PREFIX/lib -Wl,-rpath,$CONDA_PREFIX/lib ${LDFLAGS:-}"
            export NEXUS_SKIP_SYSTEM_PACKAGES=1
            export NEXUS_SKIP_GPU_CHECK="${NEXUS_SKIP_GPU_CHECK:-1}"
            export UV_CACHE_DIR="${UV_CACHE_DIR:-$WORK/nexus-cache/uv}"
            export UV_PYTHON_INSTALL_DIR="${UV_PYTHON_INSTALL_DIR:-$NRDSTOR/uv-python}"
            export HF_HOME="${HF_HOME:-$WORK/nexus-cache/huggingface}"
            export XDG_CACHE_HOME="${XDG_CACHE_HOME:-$WORK/nexus-cache}"
            mkdir -p "$UV_CACHE_DIR" "$UV_PYTHON_INSTALL_DIR" "$HF_HOME" "$XDG_CACHE_HOME"
            ;;
        *) die "NEXUS_PLATFORM must be auto, linux or swan." ;;
    esac
    [[ "$(uname -s)" == Linux && "$(uname -m)" == x86_64 ]] || \
        die "The supplied vLLM CUDA wheel requires x86-64 Linux. See README for other environments."
    install_platform="$platform"
    info "Installation profile: $install_platform"
}

ensure_system_tools() {
    if [[ "${NEXUS_SKIP_SYSTEM_PACKAGES:-0}" == 1 ]]; then
        info "Using preinstalled/user-space build dependencies"
        return
    fi
    local packages=(
        curl
        git
        build-essential
        clang-18
        llvm-18-dev
        libclang-18-dev
        nlohmann-json3-dev
        libcurl4-openssl-dev
        ninja-build
        util-linux
    )

    info "Installing required system packages"

    command -v apt-get >/dev/null 2>&1 || die "Provide build dependencies first and set NEXUS_SKIP_SYSTEM_PACKAGES=1 on non-Debian Linux."
    if [[ "$(id -u)" -eq 0 ]]; then
        apt-get update
        apt-get install -y "${packages[@]}"
    elif command -v sudo >/dev/null 2>&1; then
        sudo apt-get update
        sudo apt-get install -y "${packages[@]}"
    else
        die "sudo is required to install Nexus build dependencies."
    fi
}
ensure_uv() {
    if command -v uv >/dev/null 2>&1; then
        echo "uv already installed: $(uv --version)"
        return
    fi
    if [[ -x "$HOME/.local/bin/uv" ]]; then
        export PATH="$HOME/.local/bin:$PATH"
        echo "uv found: $(uv --version)"
        return
    fi
    info "Installing uv"
    curl -LsSf https://astral.sh/uv/install.sh | sh
    export PATH="$HOME/.local/bin:$PATH"
    if [[ -f "$HOME/.local/bin/env" ]]; then
        source "$HOME/.local/bin/env"
    fi
    command -v uv >/dev/null 2>&1 || die "uv installation failed."
}

create_venv() {
    cd "$nexus_directory"
    if [[ ! -d "$venv_directory" ]]; then
        info "Creating Python 3.12 virtual environment"
        uv venv \
            --python 3.12 \
            --seed \
            --managed-python \
            "$venv_directory"
    else
        echo "Virtual environment already exists:"
        echo "  $venv_directory"
    fi
    source "$venv_directory/bin/activate"
    mkdir -p "$models_directory"
}

install_cmake() {
    source "$venv_directory/bin/activate"

    if [[ -x "$venv_directory/bin/cmake" ]]; then
        echo "CMake already installed: $("$venv_directory/bin/cmake" --version | head -n 1)"
        return
    fi

    info "Installing CMake"

    uv pip install "cmake>=4.0"
}

build_nexus() {
    source "$venv_directory/bin/activate"

    info "Building Nexus"

    if [[ "${NEXUS_REBUILD:-0}" == 1 ]]; then
        rm -rf "$build_directory"
    fi
    local cmake_options=()
    if [[ "$install_platform" == swan ]]; then
        cmake_options+=("-DCMAKE_C_COMPILER=$CC" "-DCMAKE_CXX_COMPILER=$CXX"
            "-DCMAKE_CXX_FLAGS=$CXXFLAGS" "-DCMAKE_EXE_LINKER_FLAGS=$LDFLAGS")
    fi

    if [[ "$install_platform" != swan ]]; then
        local llvm_config
        llvm_config="$(command -v llvm-config-18 || command -v llvm-config)"
        [[ "$("$llvm_config" --version)" == 18.* ]] || die "LLVM 18 required."
        local llvm_dir
        llvm_dir="$("$llvm_config" --cmakedir)"
        cmake_options+=("-DCMAKE_C_COMPILER=$(command -v clang-18 || command -v clang)" "-DCMAKE_CXX_COMPILER=$(command -v clang++-18 || command -v clang++)" "-DLLVM_DIR=$llvm_dir")
        if [[ -f "$(dirname "$llvm_dir")/clang/ClangConfig.cmake" ]]; then
            cmake_options+=("-DClang_DIR=$(dirname "$llvm_dir")/clang")
        fi
    fi
    "$venv_directory/bin/cmake" \
        -S "$nexus_directory" \
        -B "$build_directory" \
        -G Ninja \
        -DCMAKE_BUILD_TYPE=Debug "${cmake_options[@]}"

    "$venv_directory/bin/cmake" \
        --build "$build_directory" \
        --target Nexus \
        --parallel "${NEXUS_BUILD_JOBS:-1}" \
        2>&1 | tee -a "$install_log" | awk '/^\[[0-9]+\/[0-9]+\]/ { print; fflush() }' >&3

    if [[ ! -x "$nexus_binary" ]]; then
        die "Nexus executable was not created: $nexus_binary"
    fi

    echo "Nexus executable:"
    echo "  $nexus_binary"
}

install_vllm() {
    source "$venv_directory/bin/activate"

    if python - <<'PY_CHECK'
from importlib.metadata import version, PackageNotFoundError
try:
    ok = version("vllm") == "0.28.0+cu129" and version("torchcodec") == "0.17.0+cpu"
except PackageNotFoundError:
    ok = False
raise SystemExit(0 if ok else 1)
PY_CHECK
    then
        info "Requested vLLM and CPU TorchCodec already installed"
        return
    fi
    info "Installing vLLM $vllm_version with CUDA 12.9"

    uv pip install \
        "$vllm_wheel" \
        --extra-index-url "$pytorch_index" \
        --index-strategy unsafe-best-match

    info "Replacing TorchCodec with CPU build"

    uv pip uninstall torchcodec || true

    uv pip install \
        "torchcodec==0.17.0+cpu" \
        --index-url "https://download.pytorch.org/whl/cpu"
}

verify_installation() {
    source "$venv_directory/bin/activate"
    info "Checking Python / PyTorch / TorchCodec / CUDA / vLLM"

    NEXUS_SKIP_GPU_CHECK="${NEXUS_SKIP_GPU_CHECK:-0}" python - <<'PY'
import os
import torch
import torchcodec
import vllm
import z3
import huggingface_hub

print("Torch:", torch.__version__)
print("TorchCodec:", torchcodec.__version__)
print("CUDA:", torch.version.cuda)
print("GPU available:", torch.cuda.is_available())
print("vLLM:", vllm.__version__)
print("Z3:", z3.get_version_string())
print("Hugging Face Hub:", huggingface_hub.__version__)
if torch.version.cuda != "12.9":
    raise SystemExit("ERROR: expected the CUDA 12.9 PyTorch build.")

if not torch.cuda.is_available() and os.environ["NEXUS_SKIP_GPU_CHECK"] != "1":
    raise SystemExit("ERROR: CUDA GPU is not available to PyTorch.")
PY

    if [[ "${NEXUS_SKIP_GPU_CHECK:-0}" != 1 ]] && command -v nvidia-smi >/dev/null 2>&1; then
        echo
        nvidia-smi
    fi
}

download_model() {
    local repo="$1"
    local destination="$2"
    source "$venv_directory/bin/activate"
    # snapshot_download reuses cached files and resumes incomplete downloads.
    # A config.json alone does not prove that the model weights are complete.
    printf 'Repository: %s\n' "$repo" >> "$install_log"
    model_repo="$repo" model_destination="$destination" python - 2>&1 <<'PY' | tee -a "$install_log"
import os
from huggingface_hub import snapshot_download
repo = os.environ["model_repo"]
destination = os.environ["model_destination"]
token = os.environ.get("HF_TOKEN") or None
snapshot_download(
    repo_id=repo,
    local_dir=destination,
    token=token,
)
PY
}

download_all_models() {
    if (( ${#selected_models[@]} == 0 )); then
        echo "Local model downloads: skipped"
        return 0
    fi
    mkdir -p "$models_directory"
    df -h "$models_directory" >> "$install_log" 2>&1 || true
    local i=0 model total="${#selected_models[@]}"
    for model in "${selected_models[@]}"; do
        i=$((i+1))
        printf '\n[%s/%s] Downloading %s ...\n' "$i" "$total" "$model"
        printf '\n=== Model %s ===\n' "$model" >> "$install_log"
        case "$model" in
            gpt-oss-20b) download_model "$gpt_oss_repo" "$gpt_oss_directory" ;;
            gpt-oss-120b) download_model "$gpt_oss_120b_repo" "$gpt_oss_120b_directory" ;;
            qwen3-8b) download_model "$qwen_repo" "$qwen_directory" ;;
            qwen3-32b) download_model "$qwen_32b_repo" "$qwen_32b_directory" ;;
            codellama-7b-instruct) download_model "$codellama_repo" "$codellama_directory" ;;
            llama-3.3-70b-instruct) download_model "$llama_70b_repo" "$llama_70b_directory" ;;
        esac
        printf '[OK] %s ready\n' "$model"
    done
}

command -v flock >/dev/null || die "flock required."
exec 8>>"$HOME/.nexus-unified-serial.lock"
flock -n 8 || die "Another Nexus controller is active."
exec 9>>"$root_directory/.controller.lock"
flock -n 9 || die "Another project controller is active."

echo "Installing Nexus"
exec 3>&1
start_install_log nexus

if (( models_only )); then
    if (( ${#selected_models[@]} == 0 )); then
        info "No models selected. Nothing to download."
        exit 0
    fi
    [[ -x "$venv_directory/bin/python" ]] || die "Install Nexus before using --models-only."
    if [[ -n "${WORK:-}" && "${SLURM_CLUSTER_NAME:-}" == swan ]]; then
        export HF_HOME="${HF_HOME:-$WORK/nexus-cache/huggingface}"
    fi
    # The Swan profile activates the existing dependency environment.
    case "${NEXUS_PLATFORM:-auto}" in
        swan) run_step "Platform dependencies" prepare_platform ;;
        auto)
            case "$(hostname -s).$(hostname -d 2>/dev/null || true)" in
                *.swan|*.swan.*) run_step "Platform dependencies" prepare_platform ;;
                *) if [[ "${SLURM_CLUSTER_NAME:-}" == swan ]]; then run_step "Platform dependencies" prepare_platform; fi ;;
            esac ;;
    esac
    run_step "Python package manager" ensure_uv
    source "$venv_directory/bin/activate"
    run_step "Inference engine" install_vllm
    run_step "Python dependencies" uv pip install z3-solver huggingface-hub openpyxl
    run_step "Inference checks" verify_installation
    download_all_models
    echo "Installation completed successfully."
    exit 0
fi
run_step "Platform dependencies" prepare_platform
run_step "System dependencies" ensure_system_tools
run_step "Python package manager" ensure_uv
run_step "Python environment" create_venv
run_step "CMake" install_cmake
run_step "Nexus build" build_nexus
run_step "Python dependencies" uv pip install z3-solver huggingface-hub 'openpyxl>=3.1,<4'
if (( ${#selected_models[@]} )); then
    run_step "Inference engine" install_vllm
    run_step "Inference checks" verify_installation
else
    run_step "Python dependency checks" "$venv_directory/bin/python" -c 'import z3, openpyxl; print("Z3:", z3.get_version_string())'
    echo "Local inference engine: skipped (API-only installation)"
fi
run_step "Build verification" "$venv_directory/bin/python" "$root_directory/runner.py" build-receipt
download_all_models

echo "Installation completed successfully."
