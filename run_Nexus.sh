#!/bin/bash

set -euo pipefail

root_directory="$(cd "$(dirname "$0")" && pwd -P)"

nexus_binary="${NEXUS_BIN:-$root_directory/cmake-build-debug/Nexus}"
models_directory="$root_directory/models"

venv_directory="$root_directory/.venv"
benchmarks_directory="$root_directory/benchmarks"
results_directory="$root_directory/results_Nexus"
excel_file="$root_directory/results_Nexus.xlsx"

host="127.0.0.1"
port="${NEXUS_PORT:-8000}"

all_models=(gpt-oss-20b gpt-oss-120b Qwen3-8B Qwen3-32B CodeLlama-7B-Instruct Llama-3.3-70B-Instruct)

usage() {
    echo "Usage: bash run_Nexus.sh [--resume] [--run N] --models MODEL ... | none | all"
    echo "Run the selected models sequentially; preserve the shared Excel workbook."
    echo "  --run N         Repetition number (default 1, range 1..99999)."
    echo "  --resume        Continue the selected repetition; skip completed benchmarks."
    echo "Existing repetitions are never reset; select a new --run or use --resume."
    echo "  --models none   Do not run any models."
    echo "  --models all    Select all six models."
    echo "  --help          Show this help."
    echo "Without arguments, show this help without running any models."
    echo "Automatic inference settings (no environment variables required):"
    echo "  GPT-OSS: original inference and server settings; no new diagnostic I/O by default."
    echo "  Qwen3: thinking enabled, qwen3 reasoning parser, model-card sampling, xgrammar, compact JSON, default completion limit."
    echo "  CodeLlama/Llama: original strict schema, xgrammar, compact JSON, default completion limit and sampling."
    echo "  Optional GPT diagnostic run: NEXUS_DEBUG_GPT=1 (not the baseline)."
    echo "Optional overrides for non-GPT models only:"
    echo "  NEXUS_MAX_OUTPUT_TOKENS=<positive integer>"
    echo "  NEXUS_STRUCTURED_OUTPUT_BACKEND=auto|xgrammar|guidance"
    echo "  NEXUS_DISABLE_JSON_WHITESPACE=0|1 (1 requires xgrammar/guidance)."
    printf '  %s\n' "${all_models[@]}"
}

if [[ "${1:-}" == --help || "${1:-}" == -h ]]; then
    usage
    exit 0
fi
resume=0
run_id=1
run_seen=0
while (( $# )); do
    case "$1" in
        --resume) resume=1; shift ;;
        --run)
            [[ $run_seen == 0 && $# -ge 2 && "${2:-}" =~ ^[1-9][0-9]{0,4}$ ]] || {
                echo "--run requires one integer in 1..99999." >&2; exit 1;
            }
            run_id="$2"; run_seen=1; shift 2 ;;
        *) break ;;
    esac
done
selected_models=()
if (( $# == 0 )); then
    usage
    if (( resume )); then exit 1; fi
    exit 0
else
    if [[ "$1" != --models || $# -lt 2 ]]; then
        echo "Expected --models followed by none, all, or model names." >&2
        usage >&2
        exit 1
    fi
    shift
    if (( $# == 1 )) && [[ "${1,,}" == none ]]; then
        selected_models=()
    elif (( $# == 1 )) && [[ "${1,,}" == all ]]; then
        selected_models=("${all_models[@]}")
    else
        for model in "$@"; do
            case "$model" in
                gpt-oss-20b|gpt-oss-120b|Qwen3-8B|Qwen3-32B|CodeLlama-7B-Instruct|Llama-3.3-70B-Instruct) ;;
                *) echo "Unsupported local model: $model (none/all must be used alone)." >&2; exit 1 ;;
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
if (( ${#selected_models[@]} == 0 )); then
    echo "No models selected. Nothing to run."
    exit 0
fi

# Validate the effective model-local options before launching a GPU server.
validate_inference_options() {
    if [[ -n "${NEXUS_MAX_OUTPUT_TOKENS:-}" ]]; then
        if ! [[ "$NEXUS_MAX_OUTPUT_TOKENS" =~ ^[0-9]+$ ]]; then
            echo "NEXUS_MAX_OUTPUT_TOKENS must be a positive integer." >&2
            exit 1
        fi
        # Normalize leading zeros before checking the signed C++ int range.
        local token_limit="$NEXUS_MAX_OUTPUT_TOKENS"
        while [[ "$token_limit" == 0* && ${#token_limit} -gt 1 ]]; do token_limit="${token_limit#0}"; done
        if [[ "$token_limit" == 0 || ${#token_limit} -gt 10 ]] ||
           { [[ ${#token_limit} -eq 10 ]] && [[ "$token_limit" > 2147483647 ]]; }; then
            echo "NEXUS_MAX_OUTPUT_TOKENS must be within 1..2147483647." >&2
            exit 1
        fi
        export NEXUS_MAX_OUTPUT_TOKENS="$token_limit"
    fi
    case "${NEXUS_STRUCTURED_OUTPUT_BACKEND:-auto}" in
        auto|xgrammar|guidance) ;;
        *) echo "NEXUS_STRUCTURED_OUTPUT_BACKEND must be auto, xgrammar or guidance." >&2; exit 1 ;;
    esac
    case "${NEXUS_DISABLE_JSON_WHITESPACE:-0}" in
        0) ;;
        1)
            case "${NEXUS_STRUCTURED_OUTPUT_BACKEND:-auto}" in
                xgrammar|guidance) ;;
                *) echo "Compact JSON requires an explicit xgrammar or guidance backend." >&2; exit 1 ;;
            esac ;;
        *) echo "NEXUS_DISABLE_JSON_WHITESPACE must be 0 or 1." >&2; exit 1 ;;
    esac
}

timeout=600
max_syntactic_refinements=10
max_semantic_refinements=10

if [[ ! -d "$benchmarks_directory" ]]; then
    echo "Benchmarks folder not found: $benchmarks_directory"
    exit 1
fi

if [[ ! -x "$nexus_binary" ]]; then
    echo "Nexus executable not found: $nexus_binary"
    exit 1
fi

if [[ ! -x "$venv_directory/bin/python" || ! -x "$venv_directory/bin/vllm" ]]; then
    echo "vLLM not found: $venv_directory/bin/vllm"
    exit 1
fi

if ! command -v curl >/dev/null 2>&1; then
    echo "curl is required."
    exit 1
fi

# The C++ executable derives its workbook location from its canonical path.
if [[ "$(dirname "$(dirname "$(realpath "$nexus_binary")")")" != "$root_directory" ]]; then
    echo "NEXUS_BIN must be an executable inside a build directory of this project." >&2
    exit 1
fi
if curl -sf --max-time 5 "http://$host:$port/v1/models" >/dev/null 2>&1; then
    echo "A vLLM server is already running on port $port."
    echo "Stop it before running this script."
    exit 1
fi

# 
# Do not delete the shared workbook or results of earlier model runs.
# Only one runner may write to the project's workbook at a time.
if ! command -v flock >/dev/null 2>&1; then
    echo "flock is required to protect the shared Excel workbook." >&2
    exit 1
fi
exec 9>"$root_directory/.nexus-run.lock"
if ! flock -n 9; then
    echo "Another Nexus run is active. Run models sequentially." >&2
    exit 1
fi

for model in "${selected_models[@]}"; do
    if [[ ! -f "$models_directory/$model/config.json" ]]; then
        echo "Model not found: $models_directory/$model" >&2
        exit 1
    fi
done

# Checkpoints are separate from the research output and Excel schema.
# A single in-flight workbook backup protects the last committed results if
# the process is interrupted while OpenXLSX is saving the next record.
checkpoint_root="$root_directory/.nexus-checkpoints"
mkdir -p "$checkpoint_root"
pending="$checkpoint_root/.pending"
committed="$checkpoint_root/.committed"

restore_pending() {
    [[ -d "$pending" ]] || return 0
    echo "Recovering interrupted benchmark (restoring last committed workbook)." >&2
    local marker
    IFS= read -r marker < "$pending/marker"
    if [[ -f "$pending/workbook.xlsx" ]]; then
        cp "$pending/workbook.xlsx" "$checkpoint_root/.restore.xlsx"
        mv -f "$checkpoint_root/.restore.xlsx" "$excel_file"
    else
        rm -f "$excel_file"
    fi
    rm -f "$marker"
    rm -rf "$committed"
    mv "$pending" "$committed"
    rm -rf "$committed"
}

begin_record() {
    local marker="$1"
    local staging
    staging="$(mktemp -d "$checkpoint_root/.staging.XXXXXX")"
    printf '%s\n' "$marker" > "$staging/marker"
    if [[ -f "$excel_file" ]]; then
        cp "$excel_file" "$staging/workbook.xlsx"
    fi
    mv "$staging" "$pending"
}

commit_record() {
    rm -rf "$committed"
    mv "$pending" "$committed"
    rm -rf "$committed"
}

workbook_valid() {
    "$venv_directory/bin/python" - "$excel_file" <<'PY_CHECK_XLSX'
import sys, zipfile
try:
    with zipfile.ZipFile(sys.argv[1]) as z:
        ok = "xl/workbook.xml" in z.namelist() and z.testzip() is None
except (OSError, zipfile.BadZipFile):
    ok = False
raise SystemExit(0 if ok else 1)
PY_CHECK_XLSX
}

workbook_has_sheet() {
    [[ -f "$excel_file" ]] || return 1
    "$venv_directory/bin/python" - "$excel_file" "$1" <<'PY_SHEET'
import sys, zipfile, xml.etree.ElementTree as ET
with zipfile.ZipFile(sys.argv[1]) as z:
    root = ET.fromstring(z.read("xl/workbook.xml"))
    raise SystemExit(0 if any(e.get("name", "").casefold() == sys.argv[2].casefold()
                              for e in root.findall(".//{*}sheet")) else 1)
PY_SHEET
}

restore_pending
rm -rf "$committed"
# Staging directories left before the transaction began are not committed.
find "$checkpoint_root" -maxdepth 1 -type d -name '.staging.*' -exec rm -rf {} +
if [[ -f "$excel_file" ]] && ! workbook_valid; then
    echo "Existing workbook is unreadable. Restore a backup before continuing." >&2
    exit 1
fi

# Use the input tree as the authoritative benchmark list, rather than stale
# C files left in a model's previous results directory.
benchmark_list="$checkpoint_root/benchmark-list.bin"
find "$benchmarks_directory" -type d -name generated -prune -o \
    -type f -name '*.c' -print0 | sort -z > "$benchmark_list"
[[ -s "$benchmark_list" ]] || { echo "No C benchmarks found." >&2; exit 1; }

# Include the effective inference settings and benchmark contents in the
# experiment identity. We deliberately do not hash multi-GB model weights.
experiment_signature() {
    local model_directory="$1" llm_model="$2" reasoning_parser="$3"
    local effective_tp=1 effective_context=""
    case "$llm_model" in
        gpt-oss-20b|gpt-oss-120b) ;;
        *)
            [[ "$llm_model" != Llama-3.3-70B-Instruct ]] || effective_tp=2
            effective_tp="${NEXUS_TENSOR_PARALLEL_SIZE:-$effective_tp}"
            effective_context="${NEXUS_MAX_MODEL_LEN:-}"
            ;;
    esac
    {
        printf '%s\n' "$root_directory" "$llm_model" "$run_id" "$reasoning_parser" \
            "$timeout" "$max_syntactic_refinements" "$max_semantic_refinements" \
            "$effective_tp" "$effective_context" "${NEXUS_MAX_OUTPUT_TOKENS:-}" \
            "${NEXUS_STRUCTURED_OUTPUT_BACKEND:-}" "${NEXUS_DISABLE_JSON_WHITESPACE:-}" \
            "${NEXUS_DEBUG_GPT:-0}"
        sha256sum "$nexus_binary" "$root_directory/candidate_grammar.txt" \
            "$root_directory/run_Nexus.sh" "$model_directory/config.json" "$benchmark_list"
        if [[ -f "$model_directory/generation_config.json" ]]; then
            sha256sum "$model_directory/generation_config.json"
        fi
        # Include supporting input files (e.g. headers), not generated outputs.
        find "$benchmarks_directory" -type d -name generated -prune -o \
            -type f -print0 | sort -z | xargs -0 -r sha256sum
    } | sha256sum | cut -d ' ' -f 1
}

check_gpu() {
    local model="$1" required=1
    case "$model" in
        gpt-oss-20b|gpt-oss-120b) ;;
        *)
            [[ "$model" != Llama-3.3-70B-Instruct ]] || required=2
            required="${NEXUS_TENSOR_PARALLEL_SIZE:-$required}"
            ;;
    esac
    "$venv_directory/bin/python" - "$required" <<'PY_GPU'
import sys, torch
try:
    required = int(sys.argv[1])
except ValueError:
    raise SystemExit("Invalid tensor parallel size")
count = torch.cuda.device_count()
if required < 1 or not torch.cuda.is_available() or count < required:
    raise SystemExit(f"CUDA GPU check failed: need {required}, visible {count}")
for i in range(required):
    print(f"GPU {i}: {torch.cuda.get_device_name(i)}")
PY_GPU
}

had_errors=0
server_pid=""

stop_server() {
    if [[ -n "$server_pid" ]] && kill -0 "$server_pid" 2>/dev/null; then
        kill "$server_pid" 2>/dev/null || true
        wait "$server_pid" 2>/dev/null || true
    fi
    server_pid=""
}

trap stop_server EXIT
trap 'stop_server; exit 130' INT TERM

start_server() {
    local model_directory="$1"
    local llm_model="$2"
    local reasoning_parser="$3"
    local server_log="$results_directory/$llm_model/Run$run_id/vllm.log"
    local tensor_parallel_size=1
    if [[ "$llm_model" == "Llama-3.3-70B-Instruct" ]]; then
        tensor_parallel_size=2
    fi
    tensor_parallel_size="${NEXUS_TENSOR_PARALLEL_SIZE:-$tensor_parallel_size}"
    if [[ ! -f "$model_directory/config.json" ]]; then
        echo "Model not found: $model_directory"
        exit 1
    fi
    local command=(
        "$venv_directory/bin/vllm" serve "$model_directory"
        --served-model-name "$llm_model"
        --host "$host"
        --port "$port"
    )
    if [[ -n "$reasoning_parser" ]]; then
        command+=(--reasoning-parser "$reasoning_parser")
    fi
    # Use exactly the original GPT-OSS launch flags (default TP=1, context auto).
    case "$llm_model" in
        gpt-oss-20b|gpt-oss-120b) ;;
        *)
            command+=(--tensor-parallel-size "$tensor_parallel_size")
            if [[ -n "${NEXUS_MAX_MODEL_LEN:-}" ]]; then
                command+=(--max-model-len "$NEXUS_MAX_MODEL_LEN")
            fi
            ;;
    esac
    # Diagnostic options: keep the exact original response schema and reasoning parser.
    if [[ -n "${NEXUS_STRUCTURED_OUTPUT_BACKEND:-}" ]]; then
        command+=(--structured-outputs-config.backend "$NEXUS_STRUCTURED_OUTPUT_BACKEND")
    fi
    if [[ "${NEXUS_DISABLE_JSON_WHITESPACE:-0}" == 1 ]]; then
        command+=(--structured-outputs-config.disable_any_whitespace=true)
    fi
    if (( resume )) && [[ -f "$server_log" ]]; then
        mv "$server_log" "$server_log.$(date +%Y%m%dT%H%M%S).$$.previous"
    fi
    echo "Inference options: max output tokens=${NEXUS_MAX_OUTPUT_TOKENS:-unset}, backend=${NEXUS_STRUCTURED_OUTPUT_BACKEND:-auto}, compact JSON=${NEXUS_DISABLE_JSON_WHITESPACE:-0}"
    VLLM_USE_FLASHINFER_SAMPLER=0 "${command[@]}" > "$server_log" 2>&1 9>&- &
    server_pid=$!
    local startup_start=$SECONDS
    while ! curl -sf --max-time 5 "http://$host:$port/v1/models" >/dev/null 2>&1; do
        if ! kill -0 "$server_pid" 2>/dev/null; then
            echo "vLLM failed to start. See: $server_log"
            exit 1
        fi
        if (( SECONDS - startup_start >= 900 )); then
            echo "Timed out waiting for vLLM. See: $server_log"
            exit 1
        fi
        sleep 5
    done
}

run_model() {
    local model_directory="$1"
    local llm_model="$2"
    local reasoning_parser="$3"
    local model_benchmarks_directory="$results_directory/$llm_model/Run$run_id"
    # Model-local defaults are exported to both vLLM and the Nexus executable.
    # Bash restores the caller's variables when run_model returns.
    case "$llm_model" in
        gpt-oss-20b|gpt-oss-120b)
            # Never apply experimental inference settings to GPT-OSS.
            local -x NEXUS_MAX_OUTPUT_TOKENS=""
            local -x NEXUS_STRUCTURED_OUTPUT_BACKEND=""
            local -x NEXUS_DISABLE_JSON_WHITESPACE=""
            ;;
        Qwen3-8B|Qwen3-32B)
            local -x NEXUS_MAX_OUTPUT_TOKENS="${NEXUS_MAX_OUTPUT_TOKENS:-}"
            local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-xgrammar}"
            # Compact output is a decoder option, not a change to the schema.
            local compact_default=1
            if [[ "$NEXUS_STRUCTURED_OUTPUT_BACKEND" == auto ]]; then compact_default=0; fi
            local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-$compact_default}"
            ;;
        CodeLlama-7B-Instruct|Llama-3.3-70B-Instruct)
            # Previous defaults: auto backend, non-compact JSON.
            # Use compact decoding to prevent runaway JSON whitespace, without a token cap.
            local -x NEXUS_MAX_OUTPUT_TOKENS="${NEXUS_MAX_OUTPUT_TOKENS:-}"
            local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-xgrammar}"
            local compact_default=1
            if [[ "$NEXUS_STRUCTURED_OUTPUT_BACKEND" == auto ]]; then compact_default=0; fi
            local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-$compact_default}"
            ;;
    esac
    validate_inference_options
    local state="$checkpoint_root/$llm_model/Run$run_id"
    local sheet_name="${llm_model}_Run${run_id}"
    local signature
    signature="$(experiment_signature "$model_directory" "$llm_model" "$reasoning_parser")"
    # Check the actual workbook for this repetition before touching output.
    local sheet_exists=0
    if workbook_has_sheet "$sheet_name"; then sheet_exists=1; fi
    if [[ -f "$state/signature" ]]; then
        if (( ! resume )); then
            echo "Run already exists: $llm_model Run$run_id. Use --resume or a new --run." >&2
            exit 1
        fi
        if [[ "$(cat "$state/signature")" != "$signature" ]]; then
            echo "Resume refused for $llm_model Run$run_id: experiment files/settings changed." >&2
            exit 1
        fi
        if [[ -d "$state/done" && -n "$(find "$state/done" -type f ! -name '*.tmp' -print -quit)" ]]; then
            if (( ! sheet_exists )) || [[ ! -d "$model_benchmarks_directory" ]]; then
                echo "Resume refused: checkpointed records exist but their sheet or results directory is missing." >&2
                exit 1
            fi
        fi
    else
        # Never adopt or overwrite orphaned results (including a manually made sheet).
        if [[ -e "$state" || -e "$model_benchmarks_directory" ]] || (( sheet_exists )); then
            echo "Run has results or state without a signature; restore the matching backup or choose a new --run." >&2
            exit 1
        fi
        mkdir -p "$(dirname "$state")"
        # Publish the initial state atomically, before any output is written.
        local initial_state
        initial_state="$(mktemp -d "$(dirname "$state")/.init.XXXXXX")"
        mkdir "$initial_state/done"
        printf '%s\n' "$signature" > "$initial_state/signature"
        mv -T "$initial_state" "$state"
    fi
    mkdir -p "$model_benchmarks_directory" "$state/done"
    cp -r "$benchmarks_directory"/. "$model_benchmarks_directory/"
    local source_input relative_path source_code source_directory marker key rc
    local completed=0 skipped=0 failed=0 server_started=0
    echo
    echo "Starting model: $llm_model Run$run_id"
    while IFS= read -r -d '' source_input; do
        relative_path="${source_input#$benchmarks_directory/}"
        source_code="$model_benchmarks_directory/$relative_path"
        source_directory="$(dirname "$source_code")"
        key="$(printf '%s' "$relative_path" | sha256sum | cut -d ' ' -f 1)"
        marker="$state/done/$key"
        if (( resume )) && [[ -f "$marker" ]]; then
            echo "Skipping completed: $llm_model Run$run_id -> $relative_path"
            skipped=$((skipped + 1))
            continue
        fi
        if (( ! server_started )); then
            check_gpu "$llm_model"
            start_server "$model_directory" "$llm_model" "$reasoning_parser"
            server_started=1
        fi
        if ! kill -0 "$server_pid" 2>/dev/null; then
            echo "vLLM stopped unexpectedly for $llm_model." >&2
            exit 1
        fi
        begin_record "$marker"
        rm -rf "$source_directory/generated"
        echo "$llm_model Run$run_id -> $relative_path"
        # Exit 124 is Nexus's recorded timeout verdict, not an external kill.
        if VLLM_BASE_URL="http://$host:$port" \
            "$nexus_binary" "$source_code" "llm-model=$llm_model" \
            "max-syntactic-refinements=$max_syntactic_refinements" \
            "max-semantic-refinements=$max_semantic_refinements" "timeout=$timeout" "run-id=$run_id"; then
            rc=0
        else
            rc=$?
        fi
        if (( rc == 0 || rc == 124 )) && workbook_has_sheet "$sheet_name" && kill -0 "$server_pid" 2>/dev/null; then
            printf 'exit=%s\npath=%s\n' "$rc" "$relative_path" > "$marker.tmp"
            mv -f "$marker.tmp" "$marker"
            commit_record
            completed=$((completed + 1))
        else
            # A process error is retryable. Keep a valid recorded error row;
            # restore the last committed workbook if it cannot be read.
            if workbook_valid && workbook_has_sheet "$sheet_name"; then
                commit_record
            else
                restore_pending
            fi
            printf '%s\t%s\n' "$rc" "$relative_path" >> "$state/errors.tsv"
            echo "Benchmark failed (exit $rc or missing run worksheet/server): $relative_path; retry with --resume." >&2
            had_errors=1
            failed=$((failed + 1))
            if (( rc == 0 || rc == 124 )) && ! workbook_has_sheet "$sheet_name"; then
                echo "Expected worksheet missing. Rebuild Nexus with the matching Multi-Run source before retrying." >&2
                exit 1
            fi
            if ! kill -0 "$server_pid" 2>/dev/null; then
                echo "vLLM stopped unexpectedly for $llm_model." >&2
                exit 1
            fi
        fi
    done < "$benchmark_list"
    echo "Model summary: completed=$completed skipped=$skipped retryable_errors=$failed"
    stop_server
    if (( server_started )); then sleep 5; fi

    echo "Finished model: $llm_model Run$run_id"
}

for model in "${selected_models[@]}"; do
    reasoning_parser=""
    case "$model" in
        gpt-oss-20b|gpt-oss-120b) reasoning_parser="openai_gptoss" ;;
        # Qwen3 thinking requires its own parser; GPT and Llama are unchanged here.
        Qwen3-8B|Qwen3-32B) reasoning_parser="qwen3" ;;
    esac
    run_model "$models_directory/$model" "$model" "$reasoning_parser"
done

echo
if (( had_errors )); then
    echo "Finished with retryable benchmark errors (see .nexus-checkpoints/*/Run*/errors.tsv)." >&2
else
    echo "Finished."
fi
echo "Results: $results_directory"
echo "Nexus Excel: $excel_file"

exit "$had_errors"
