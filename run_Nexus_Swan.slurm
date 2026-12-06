#!/bin/bash
# Submit with: bash run_Nexus_Swan.slurm MODEL [--resume]
# The launcher submits this same script as a Slurm batch job; the internal
# worker mode is used only by Slurm. Resource flags must be set at submission.
set -euo pipefail

usage() {
    cat <<'HELP'
Usage: bash run_Nexus_Swan.slurm MODEL [--resume]
Submit one model on HCC Swan. The runner and output format are unchanged.
  gpt-oss-20b, Qwen3-8B, CodeLlama-7B-Instruct: 1 L40S, 128G RAM
  gpt-oss-120b, Qwen3-32B: 1 H200, 128G RAM
  Llama-3.3-70B-Instruct: 2 H200, 256G RAM
Optional environment variables:
  NEXUS_SWAN_TIME         Slurm walltime (default 7-00:00:00)
  NEXUS_SWAN_RESERVATION  HCC-provided reservation name (default none)
  NEXUS_SWAN_CONDA_ENV    Existing dependency environment (default $NRDSTOR/nexus-deps)
  NEXUS_PORT             Local server port (default derived from job ID)
Jobs submitted from the same project are serialized using a singleton dependency.
HELP
}

die() { echo "ERROR: $*" >&2; exit 1; }

if [[ "${1:-}" == --help || "${1:-}" == -h || $# == 0 ]]; then
    usage
    exit 0
fi

worker=0
if [[ "$1" == --worker ]]; then
    worker=1
    shift
    [[ -n "${SLURM_JOB_ID:-}" && $# -ge 2 ]] || die 'Worker requires a Slurm allocation and project path.'
    root_directory="$1"
    shift
else
    root_directory="$(cd "$(dirname "$0")" && pwd -P)"
    [[ -z "${SLURM_JOB_ID:-}" ]] || die 'Submit from a login node, not inside another Slurm job.'
fi

model="${1:-}"
[[ $# -ge 1 ]] || die 'Specify one model.'
shift
resume_args=()
if [[ "${1:-}" == --resume ]]; then
    resume_args=(--resume)
    shift
fi
[[ $# -eq 0 ]] || die 'Expected MODEL followed by optional --resume.'

case "$model" in
    gpt-oss-20b|Qwen3-8B|CodeLlama-7B-Instruct) constraint=gpu_l40s; gpus=1; memory=128G ;;
    gpt-oss-120b|Qwen3-32B) constraint=gpu_h200; gpus=1; memory=128G ;;
    Llama-3.3-70B-Instruct) constraint=gpu_h200; gpus=2; memory=256G ;;
    *) die "Unknown model: $model" ;;
esac

cd "$root_directory"
[[ -f run_Nexus.sh && -x cmake-build-debug/Nexus && -x .venv/bin/vllm ]] || die 'Install Nexus in this project first.'
[[ -f "models/$model/config.json" ]] || die "Download $model first."

# The tested configurations use the model's default tensor-parallel size.
# Do not allow an override to exceed or change this wrapper's allocation.
case "$model" in
    gpt-oss-20b|gpt-oss-120b) ;;
    *) [[ "${NEXUS_TENSOR_PARALLEL_SIZE:-$gpus}" == "$gpus" ]] || die 'Use the default tensor-parallel size with this wrapper.' ;;
esac

if (( ! worker )); then
    command -v sbatch >/dev/null || die 'sbatch is unavailable. Use the Swan login node.'
    mkdir -p slurm_logs
    # A stable job name per project serializes all models sharing its workbook.
    project_id="$(printf '%s' "$root_directory" | sha256sum | cut -c1-16)"
    options=(--job-name="nexus-$project_id" --dependency=singleton
        --partition=gpu --constraint="$constraint" --nodes=1 --ntasks=1
        --gres="gpu:$gpus" --cpus-per-task=8 --mem="$memory"
        --time="${NEXUS_SWAN_TIME:-7-00:00:00}" --chdir="$root_directory"
        --output="$root_directory/slurm_logs/%j-$model.log")
    if [[ -n "${NEXUS_SWAN_RESERVATION:-}" ]]; then
        options+=(--reservation="$NEXUS_SWAN_RESERVATION")
    fi
    echo "Submitting $model: $gpus GPU(s), $constraint, $memory RAM, 8 CPUs."
    exec sbatch "${options[@]}" "$root_directory/run_Nexus_Swan.slurm" \
        --worker "$root_directory" "$model" "${resume_args[@]}"
fi

: "${WORK:?Swan WORK is not set}" "${NRDSTOR:?Swan NRDSTOR is not set}"
# Environment modules and Conda activation scripts may refer to unset variables.
set +u
if ! type module >/dev/null 2>&1; then
    for init in /etc/profile.d/modules.sh /etc/profile.d/lmod.sh; do
        if [[ -r "$init" ]]; then source "$init"; break; fi
    done
fi
type module >/dev/null 2>&1 || die 'Swan module command unavailable.'
module load anaconda/25.3
module load compiler/clang/18
source "$(conda info --base)/etc/profile.d/conda.sh"
conda activate "${NEXUS_SWAN_CONDA_ENV:-$NRDSTOR/nexus-deps}"
set -u

export UV_CACHE_DIR="${UV_CACHE_DIR:-$WORK/nexus-cache/uv}"
export UV_PYTHON_INSTALL_DIR="${UV_PYTHON_INSTALL_DIR:-$NRDSTOR/uv-python}"
export HF_HOME="${HF_HOME:-$WORK/nexus-cache/huggingface}"
export XDG_CACHE_HOME="${XDG_CACHE_HOME:-$WORK/nexus-cache}"
mkdir -p "$UV_CACHE_DIR" "$UV_PYTHON_INSTALL_DIR" "$HF_HOME" "$XDG_CACHE_HOME"
echo "Job $SLURM_JOB_ID on $(hostname), model=$model, project=$root_directory"
export NEXUS_PORT="${NEXUS_PORT:-$((20000 + SLURM_JOB_ID % 40000))}"
echo "Local vLLM port: $NEXUS_PORT"
nvidia-smi
exec bash "$root_directory/run_Nexus.sh" "${resume_args[@]}" --models "$model"
