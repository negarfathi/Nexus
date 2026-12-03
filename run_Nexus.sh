#!/bin/bash

set -u

root_directory="$(cd "$(dirname "$0")" && pwd)"

nexus_binary="${NEXUS_BIN:-$root_directory/cmake-build-debug/Nexus}"
models_directory="$root_directory/models"

venv_directory="$root_directory/.venv"
benchmarks_directory="$root_directory/benchmarks"
results_directory="$root_directory/results_Nexus"
excel_file="$root_directory/results_Nexus.xlsx"

host="127.0.0.1"
# changes start
# Original lines 16-16 (removed or replaced):
# port=8000
port="${NEXUS_PORT:-8000}"

all_models=(gpt-oss-20b gpt-oss-120b Qwen3-8B Qwen3-32B CodeLlama-7B-Instruct Llama-3.3-70B-Instruct)

usage() {
    echo "Usage: bash run_Nexus.sh --models MODEL ... | none | all"
    echo "Run the selected models sequentially; preserve the shared Excel workbook."
    echo "  --models none   Do not run any models."
    echo "  --models all    Select all six models."
    echo "  --help          Show this help."
    echo "Without arguments, show this help without running any models."
    # changes start
    echo "Automatic inference settings (no environment variables required):"
    # changes start
    # Previous: GPT settings, Qwen cap, and experimental Guidance defaults only.
    echo "  GPT-OSS: original inference and server settings; no new diagnostic I/O by default."
    # changes start
    # echo "  Qwen3: 4096 completion tokens, xgrammar, compact JSON; diverse refinement sampling."
    # # changes start
    # # Previous: echo "  CodeLlama/Llama: 4096 completion tokens, guidance, compact JSON; ordered schema and repetition penalty (pilot)."
    # echo "  CodeLlama-7B: original strict schema, auto backend, default completion limit and sampling (baseline pilot)."
    # echo "  Llama-3.3-70B: 4096 completion tokens, guidance, compact JSON; ordered schema and repetition penalty (pilot)."
    # # changes end
    # echo "  Optional GPT diagnostic run: NEXUS_DEBUG_GPT=1 (not the baseline)."
    # # changes end
    # # changes start
    # # Previous: echo "Optional overrides for Qwen3 and Llama only:"
    # echo "Optional overrides for Qwen3 and Llama-3.3-70B only:"
    # # changes end
    # changes start
    # Previous: echo "  Qwen3: xgrammar, compact JSON, default completion limit and sampling."
    # Previous: echo "  CodeLlama/Llama: original strict schema, auto backend, default completion limit and sampling."
    echo "  Qwen3: thinking enabled, qwen3 reasoning parser, model-card sampling, xgrammar, compact JSON, default completion limit."
    echo "  CodeLlama/Llama: original strict schema, xgrammar, compact JSON, default completion limit and sampling."
    # changes end
    echo "  Optional GPT diagnostic run: NEXUS_DEBUG_GPT=1 (not the baseline)."
    echo "Optional overrides for non-GPT models only:"
    # changes end
    # changes end
    echo "  NEXUS_MAX_OUTPUT_TOKENS=<positive integer>"
    echo "  NEXUS_STRUCTURED_OUTPUT_BACKEND=auto|xgrammar|guidance"
    echo "  NEXUS_DISABLE_JSON_WHITESPACE=0|1 (1 requires xgrammar/guidance)."
    # changes end
    printf '  %s\n' "${all_models[@]}"
}

if [[ "${1:-}" == --help || "${1:-}" == -h ]]; then
    usage
    exit 0
fi
selected_models=()
if (( $# == 0 )); then
    usage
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
# changes end

# changes start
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
# changes end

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

if [[ ! -x "$venv_directory/bin/vllm" ]]; then
    echo "vLLM not found: $venv_directory/bin/vllm"
    exit 1
fi

if ! command -v curl >/dev/null 2>&1; then
    echo "curl is required."
    exit 1
fi

if curl -sf "http://$host:$port/v1/models" >/dev/null 2>&1; then
    echo "A vLLM server is already running on port $port."
    echo "Stop it before running this script."
    exit 1
fi

# changes start
# Original lines 48-49 (removed or replaced):
# rm -rf "$results_directory"
# rm -f "$excel_file"
# Original lines 51-57 (removed or replaced):
# mkdir -p "$results_directory/gpt-oss-20b"
# # mkdir -p "$results_directory/Qwen3-8B"
# # mkdir -p "$results_directory/CodeLlama-7B-Instruct"
# 
# cp -r "$benchmarks_directory"/. "$results_directory/gpt-oss-20b/"
# # cp -r "$benchmarks_directory"/. "$results_directory/Qwen3-8B/"
# # cp -r "$benchmarks_directory"/. "$results_directory/CodeLlama-7B-Instruct/"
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
# changes end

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
    # changes start
    # Original lines 76-76 (removed or replaced):
    #     local server_log="/tmp/nexus_${llm_model}_vllm.log"
    local server_log="$results_directory/${llm_model}_vllm.log"
    local tensor_parallel_size=1
    if [[ "$llm_model" == "Llama-3.3-70B-Instruct" ]]; then
        tensor_parallel_size=2
    fi
    tensor_parallel_size="${NEXUS_TENSOR_PARALLEL_SIZE:-$tensor_parallel_size}"
    # changes end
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
    # changes start
    # Original lines 90-90 (removed or replaced):
    #     VLLM_USE_FLASHINFER_SAMPLER=0 "${command[@]}" > "$server_log" 2>&1 &
    # changes start
    # Previous: tensor parallel and context overrides applied to every model.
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
    # changes end
    # changes end
    # changes start
    # Diagnostic options: keep the exact original response schema and reasoning parser.
    if [[ -n "${NEXUS_STRUCTURED_OUTPUT_BACKEND:-}" ]]; then
        command+=(--structured-outputs-config.backend "$NEXUS_STRUCTURED_OUTPUT_BACKEND")
    fi
    if [[ "${NEXUS_DISABLE_JSON_WHITESPACE:-0}" == 1 ]]; then
        command+=(--structured-outputs-config.disable_any_whitespace=true)
    fi
    echo "Inference options: max output tokens=${NEXUS_MAX_OUTPUT_TOKENS:-unset}, backend=${NEXUS_STRUCTURED_OUTPUT_BACKEND:-auto}, compact JSON=${NEXUS_DISABLE_JSON_WHITESPACE:-0}"
    VLLM_USE_FLASHINFER_SAMPLER=0 "${command[@]}" > "$server_log" 2>&1 9>&- &
    # changes end
    server_pid=$!
    local waited=0
    while ! curl -sf "http://$host:$port/v1/models" >/dev/null 2>&1; do
        if ! kill -0 "$server_pid" 2>/dev/null; then
            echo "vLLM failed to start. See: $server_log"
            exit 1
        fi
        if (( waited >= 900 )); then
            echo "Timed out waiting for vLLM. See: $server_log"
            exit 1
        fi
        sleep 5
        waited=$((waited + 5))
    done
}

run_model() {
    local model_directory="$1"
    local llm_model="$2"
    local reasoning_parser="$3"
    local model_benchmarks_directory="$results_directory/$llm_model"
    # changes start
    # Model-local defaults are exported to both vLLM and the Nexus executable.
    # Bash restores the caller's variables when run_model returns.
    case "$llm_model" in
        gpt-oss-20b|gpt-oss-120b)
            # Never apply experimental inference settings to GPT-OSS.
            local -x NEXUS_MAX_OUTPUT_TOKENS=""
            local -x NEXUS_STRUCTURED_OUTPUT_BACKEND=""
            local -x NEXUS_DISABLE_JSON_WHITESPACE=""
            ;;
        # changes start
        # Retire previous automatic completion caps and Llama Guidance pilot.
        # Qwen3-8B|Qwen3-32B)
        # local -x NEXUS_MAX_OUTPUT_TOKENS="${NEXUS_MAX_OUTPUT_TOKENS:-4096}"
        # local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-xgrammar}"
        # local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-1}"
        # ;;
        # # changes start
        # # Previous: CodeLlama-7B-Instruct|Llama-3.3-70B-Instruct)
        # CodeLlama-7B-Instruct)
        # # Match the original general GPT-OSS structured-output settings.
        # # Keep diagnostics enabled; do not enable the GPT reasoning parser.
        # local -x NEXUS_MAX_OUTPUT_TOKENS=""
        # local -x NEXUS_STRUCTURED_OUTPUT_BACKEND=""
        # local -x NEXUS_DISABLE_JSON_WHITESPACE=""
        # ;;
        # Llama-3.3-70B-Instruct)
        # # changes end
        # # Guidance is experimental for the recursive Nexus schema.
        # local -x NEXUS_MAX_OUTPUT_TOKENS="${NEXUS_MAX_OUTPUT_TOKENS:-4096}"
        # local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-guidance}"
        # local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-1}"
        # ;;
        Qwen3-8B|Qwen3-32B)
            local -x NEXUS_MAX_OUTPUT_TOKENS="${NEXUS_MAX_OUTPUT_TOKENS:-}"
            local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-xgrammar}"
            # Compact output is a decoder option, not a change to the schema.
            local compact_default=1
            if [[ "$NEXUS_STRUCTURED_OUTPUT_BACKEND" == auto ]]; then compact_default=0; fi
            local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-$compact_default}"
            ;;
        CodeLlama-7B-Instruct|Llama-3.3-70B-Instruct)
            # changes start
            # Previous defaults: auto backend, non-compact JSON.
            # local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-}"
            # local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-}"
            # Use compact decoding to prevent runaway JSON whitespace, without a token cap.
            local -x NEXUS_MAX_OUTPUT_TOKENS="${NEXUS_MAX_OUTPUT_TOKENS:-}"
            local -x NEXUS_STRUCTURED_OUTPUT_BACKEND="${NEXUS_STRUCTURED_OUTPUT_BACKEND:-xgrammar}"
            local compact_default=1
            if [[ "$NEXUS_STRUCTURED_OUTPUT_BACKEND" == auto ]]; then compact_default=0; fi
            local -x NEXUS_DISABLE_JSON_WHITESPACE="${NEXUS_DISABLE_JSON_WHITESPACE:-$compact_default}"
            # changes end
            ;;
        # changes end
    esac
    validate_inference_options
    # changes end
    # changes start
    mkdir -p "$model_benchmarks_directory" || exit 1
    cp -r "$benchmarks_directory"/. "$model_benchmarks_directory/" || exit 1
    # changes end
    echo
    echo "Starting model: $llm_model"
    start_server "$model_directory" "$llm_model" "$reasoning_parser"
    while IFS= read -r -d '' source_code; do
        if ! kill -0 "$server_pid" 2>/dev/null; then
            echo "vLLM stopped unexpectedly for $llm_model."
            exit 1
        fi
        relative_path="${source_code#$model_benchmarks_directory/}"
        source_directory="$(dirname "$source_code")"
        rm -rf "$source_directory/generated"
        echo "$llm_model -> $relative_path"
        VLLM_BASE_URL="http://$host:$port" \
        "$nexus_binary" \
            "$source_code" \
            "llm-model=$llm_model" \
            "max-syntactic-refinements=$max_syntactic_refinements" \
            "max-semantic-refinements=$max_semantic_refinements" \
            "timeout=$timeout"
    done < <(
        find "$model_benchmarks_directory" \
            -type d -name generated -prune -o \
            -type f -name "*.c" -print0 | sort -z
    )
    stop_server
    sleep 5

    echo "Finished model: $llm_model"
}

# changes start
# Original lines 142-144 (removed or replaced):
# run_model "$models_directory/gpt-oss-20b" "gpt-oss-20b" "openai_gptoss"
# # run_model "$models_directory/Qwen3-8B" "Qwen3-8B" ""
# # run_model "$models_directory/CodeLlama-7B-Instruct" "CodeLlama-7B-Instruct" ""
for model in "${selected_models[@]}"; do
    reasoning_parser=""
    case "$model" in
        gpt-oss-20b|gpt-oss-120b) reasoning_parser="openai_gptoss" ;;
        # changes start
        # Qwen3 thinking requires its own parser; GPT and Llama are unchanged here.
        Qwen3-8B|Qwen3-32B) reasoning_parser="qwen3" ;;
        # changes end
    esac
    run_model "$models_directory/$model" "$model" "$reasoning_parser"
done
# changes end

echo
echo "Finished."
echo "Results: $results_directory"
echo "Nexus Excel: $excel_file"
