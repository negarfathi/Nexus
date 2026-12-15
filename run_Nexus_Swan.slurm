#!/bin/bash
# Submit from the Swan login node; --worker is internal to Slurm.
set -euo pipefail

usage() {
    cat <<'HELP'
Usage:
  bash run_Nexus_Swan.slurm MODEL [--run N] [--resume]
  bash run_Nexus_Swan.slurm --models MODEL:COUNT [MODEL:COUNT ...]
  bash run_Nexus_Swan.slurm --plan MODEL:RUN [MODEL:RUN ...]
Explicit plan: run IDs are exact; jobs are submitted in the given order with resume.
Single submission: Run1 by default; use --resume to continue an existing run.
Multiple submissions: counts are TOTAL repetitions (Run1..RunN), in model order.
  Completed repetitions are skipped by the runner; unfinished ones resume.
  The next job starts only after the preceding job succeeds.
  After failure, wait for dependent jobs to cancel, then resubmit the same list.
  For an additional repetition use MODEL --run N (or increase COUNT).
  Counts and run IDs must be integers in 1..99999 (Excel sheet-name limit).
Resources:
  gpt-oss-20b, Qwen3-8B, CodeLlama-7B-Instruct: 1 L40S, 128G RAM
  gpt-oss-120b, Qwen3-32B: 1 H200, 128G RAM
  Llama-3.3-70B-Instruct: 2 H200, 256G RAM
Environment variables:
  NEXUS_SWAN_PARTITION    gpu (default) or guest_gpu (preemptable; resume required)
  NEXUS_SWAN_ALL_H200     1 requests H200 for all models (default 0)
  NEXUS_SWAN_TIME         Slurm walltime (default 7-00:00:00)
  NEXUS_SWAN_RESERVATION  HCC-provided H200 reservation name (default none)
  NEXUS_SWAN_RESERVATION_TIME_MIN  Optional H200 minimum walltime for backfill
  NEXUS_SWAN_CONDA_ENV    Existing dependency environment (default $NRDSTOR/nexus-deps)
  NEXUS_PORT             Local server port (default derived from job ID)
HELP
}

die() { echo "ERROR: $*" >&2; exit 1; }
valid_run() { [[ "$1" =~ ^[1-9][0-9]{0,4}$ ]]; }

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

resources() {
    case "$1" in
        gpt-oss-20b|Qwen3-8B|CodeLlama-7B-Instruct) constraint=gpu_l40s; gpus=1; memory=128G ;;
        gpt-oss-120b|Qwen3-32B) constraint=gpu_h200; gpus=1; memory=128G ;;
        Llama-3.3-70B-Instruct) constraint=gpu_h200; gpus=2; memory=256G ;;
        *) die "Unknown model: $1" ;;
    esac
    # Optional all-H200 mode; default preserves tested GPU mapping.
    case "${NEXUS_SWAN_ALL_H200:-0}" in
        0) ;;
        1) constraint=gpu_h200 ;;
        *) die 'NEXUS_SWAN_ALL_H200 must be 0 or 1.' ;;
    esac
    [[ -f "models/$1/config.json" ]] || die "Download $1 first."
    # Preserve the tested model-specific allocation and tensor-parallel settings.
    case "$1" in
        gpt-oss-20b|gpt-oss-120b) ;;
        *) [[ "${NEXUS_TENSOR_PARALLEL_SIZE:-$gpus}" == "$gpus" ]] || die 'Use the default tensor-parallel size with this wrapper.' ;;
    esac
}

cd "$root_directory"
[[ -f run_Nexus.sh && -x cmake-build-debug/Nexus && -x .venv/bin/vllm ]] || die 'Install Nexus in this project first.'

parse_single() {
    model="$1"; shift
    run_id=1; run_seen=0; resume_args=()
    while (( $# )); do
        case "$1" in
            --resume) [[ ${#resume_args[@]} == 0 ]] || die 'Duplicate --resume.'; resume_args=(--resume); shift ;;
            --run)
                [[ $run_seen == 0 && $# -ge 2 ]] && valid_run "$2" || die '--run requires one integer in 1..99999.'
                run_id="$2"; run_seen=1; shift 2 ;;
            *) die "Unexpected argument: $1" ;;
        esac
    done
    resources "$model"
}

if (( ! worker )); then
    command -v sbatch >/dev/null && command -v squeue >/dev/null && command -v flock >/dev/null || die 'Use the Swan login node (sbatch, squeue, flock required).'
    project_id="$(printf '%s' "$root_directory" | sha256sum | cut -c1-16)"
    job_name="nexus-$project_id"
    multi=0
    models=(); counts=()
    if [[ "$1" == --models ]]; then
        multi=1; shift
        (( $# > 0 )) || die 'Specify MODEL:COUNT entries.'
        # Validate the entire plan before submitting anything.
        for spec in "$@"; do
            [[ "$spec" == *:* ]] || die "Expected MODEL:COUNT, got $spec."
            name="${spec%:*}"; count="${spec##*:}"
            valid_run "$count" || die "Invalid repetition count: $spec."
            resources "$name"
            for previous_model in "${models[@]}"; do
                [[ "$name" != "$previous_model" ]] || die "Duplicate model: $name"
            done
            models+=("$name"); counts+=("$count")
        done
    elif [[ "$1" == --plan ]]; then
        multi=2; shift
        (( $# > 0 )) || die 'Specify MODEL:RUN entries.'
        declare -A seen_pairs=()
        for spec in "$@"; do
            [[ "$spec" == *:* ]] || die "Expected MODEL:RUN, got $spec."
            name="${spec%:*}"; run="${spec##*:}"
            valid_run "$run" || die "Invalid run ID: $spec."
            resources "$name"
            [[ -z "${seen_pairs[$spec]:-}" ]] || die "Duplicate model/run: $spec"
            seen_pairs[$spec]=1
            models+=("$name"); counts+=("$run")
        done
    else
        parse_single "$@"
    fi

    partition="${NEXUS_SWAN_PARTITION:-gpu}"
    case "$partition" in
        gpu|guest_gpu) ;;
        *) die 'NEXUS_SWAN_PARTITION must be gpu or guest_gpu.' ;;
    esac
    if [[ "$partition" == guest_gpu ]]; then
        [[ -z "${NEXUS_SWAN_RESERVATION:-}${NEXUS_SWAN_RESERVATION_TIME_MIN:-}${SBATCH_RESERVATION:-}${SBATCH_TIME_MIN:-}" ]] || die 'Guest mode cannot use reservation or reservation time-min settings.'
        if (( multi == 0 )); then
            [[ ${#resume_args[@]} == 1 ]] || die 'Guest jobs require --resume (also enabled by --plan/--models).'
        fi
    fi

    # Serialize submissions as well as execution. A separate lock avoids
    # blocking the worker's workbook lock while the plan is being submitted.
    exec 8>"$root_directory/.nexus-submit.lock"
    flock -n 8 || die 'Another submission is in progress.'
    active="$(squeue -h -u "$USER" -n "$job_name" -o '%i')" || die 'Could not check existing jobs.'
    [[ -z "$active" ]] || die "Project already has active jobs ($active). Wait for them to finish or cancel them before resubmitting."
    mkdir -p slurm_logs
    previous_job=""
    submit_one() {
        local model="$1" run_id="$2"; shift 2
        resources "$model"
        local dependency=singleton
        if [[ -n "$previous_job" ]]; then dependency+=",afterok:$previous_job"; fi
        local options=(--parsable --job-name="$job_name" --dependency="$dependency"
            --partition="$partition" --constraint="$constraint" --nodes=1 --ntasks=1
            --gres="gpu:$gpus" --cpus-per-task=8 --mem="$memory"
            --time="${NEXUS_SWAN_TIME:-7-00:00:00}" --chdir="$root_directory"
            --output="$root_directory/slurm_logs/%j-$model-Run$run_id.log" --open-mode=append)
        if [[ -n "$previous_job" ]]; then options+=(--kill-on-invalid-dep=yes); fi
        # Keep attempts in one log; Slurm restarts the same --resume command.
        if [[ "$partition" == guest_gpu ]]; then
            options+=(--requeue)
        fi
        # H200-only reservation routing; L40S jobs stay in the general queue.
        if [[ "$constraint" == gpu_h200 && -n "${NEXUS_SWAN_RESERVATION:-}" ]]; then
            options+=(--reservation="$NEXUS_SWAN_RESERVATION")
            if [[ -n "${NEXUS_SWAN_RESERVATION_TIME_MIN:-}" ]]; then
                options+=(--time-min="$NEXUS_SWAN_RESERVATION_TIME_MIN")
            fi
        fi
        local submitted
        if ! submitted="$(sbatch "${options[@]}" "$root_directory/run_Nexus_Swan.slurm"             --worker "$root_directory" "$model" --run "$run_id" "$@")"; then
            die 'Submission failed; earlier submitted jobs may still run. Check squeue before retrying.'
        fi
        previous_job="${submitted%%;*}"
        [[ "$previous_job" =~ ^[0-9]+$ ]] || die "Unexpected sbatch response: $submitted. Check squeue before retrying."
        echo "Submitted job $previous_job: $model Run$run_id ($partition, $gpus GPU(s), $constraint, $memory RAM, 8 CPUs)."
    }
    if (( multi == 2 )); then
        for i in "${!models[@]}"; do
            submit_one "${models[i]}" "${counts[i]}" --resume
        done
    elif (( multi == 1 )); then
        for i in "${!models[@]}"; do
            for (( n=1; n<=counts[i]; n++ )); do
                submit_one "${models[i]}" "$n" --resume
            done
        done
    else
        submit_one "$model" "$run_id" "${resume_args[@]}"
    fi
    exit 0
fi

parse_single "$@"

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
echo "Job $SLURM_JOB_ID on $(hostname), model=$model, run=$run_id, project=$root_directory"
if [[ "${NEXUS_RESERVED_ISOLATED:-0}" == 1 ]]; then
    export NEXUS_PORT="${NEXUS_PORT:-$((50000 + SLURM_JOB_ID % 10000))}"
else
    export NEXUS_PORT="${NEXUS_PORT:-$((20000 + SLURM_JOB_ID % 40000))}"
fi
# The existing GPT jobs use the original 20000 + job ID % 40000 ports.
# Fail closed if this worker cannot see exactly the requested H200 devices or port is busy.
if [[ "${NEXUS_RESERVED_ISOLATED:-0}" == 1 ]]; then
    [[ "$(hostname -s)" == c0619 ]] || die 'Unexpected reserved node.'
    "$root_directory/.venv/bin/python" - "$gpus" "$NEXUS_PORT" <<'PY_ISOLATION'
import socket, sys, torch
n, port = map(int, sys.argv[1:])
assert torch.cuda.device_count() == n, f'Expected {n} visible GPUs, found {torch.cuda.device_count()}'
for i in range(n):
    name = torch.cuda.get_device_name(i)
    assert 'H200' in name, name
    print(f'Allocated CUDA device {i}: {name}')
with socket.socket() as s:
    s.bind(('127.0.0.1', port))
print('Isolated GPU and port preflight OK', flush=True)
PY_ISOLATION
fi
echo "Local vLLM port: $NEXUS_PORT"
nvidia-smi
# Accept fully processed runs with recorded benchmark errors.
run_log=$(mktemp)
trap 'rm -f "$run_log"' EXIT

set +e
bash "$root_directory/run_Nexus.sh" "${resume_args[@]}" --run "$run_id" --models "$model" 2>&1 | tee "$run_log"
status=("${PIPESTATUS[@]}")
set -e

(( status[1] == 0 )) || exit 1
rc=${status[0]}
(( rc == 1 )) || exit "$rc"

if "$root_directory/.venv/bin/python" -I - "$run_log" "$root_directory" "$model" "$run_id" <<'PY_CHECK_FINISHED'
from pathlib import Path
import re, sys, zipfile
import xml.etree.ElementTree as ET

log, root = map(Path, sys.argv[1:3])
model, run = sys.argv[3:]
lines = [x for x in log.read_text(errors="replace").splitlines() if x.strip()]

summaries = [
    m for line in lines
    if (m := re.fullmatch(
        r"Model summary: completed=(\d+) skipped=(\d+) retryable_errors=(\d+)", line))
]
assert len(summaries) == 1
completed, skipped, errors = map(int, summaries[0].groups())
assert completed + skipped + errors == 888
assert errors > 0

assert lines[-4:] == [
    f"Finished model: {model} Run{run}",
    "Finished with retryable benchmark errors (see .nexus-checkpoints/*/Run*/errors.tsv).",
    f"Results: {root}/results_Nexus",
    f"Nexus Excel: {root}/results_Nexus.xlsx"
]

state = root / ".nexus-checkpoints"
assert not (state / ".pending").exists()
assert (state / model / f"Run{run}" / "errors.tsv").is_file()
assert (root / "results_Nexus" / model / f"Run{run}").is_dir()

with zipfile.ZipFile(root / "results_Nexus.xlsx") as z:
    assert z.testzip() is None
    tree = ET.fromstring(z.read("xl/workbook.xml"))
    assert any(e.get("name") == f"{model}_Run{run}"
               for e in tree.findall(".//{*}sheet"))
PY_CHECK_FINISHED
then
    echo "Run finished with recorded benchmark errors; continuing the job chain."
    exit 0
fi

exit "$rc"

