#!/bin/bash

root_directory="$(cd "$(dirname "$0")" && pwd)"

# Explicit tool order, with optional repetition counts.
legacy_tools=(Athena MuVal UAutomizer AProVE CPAchecker 2LS PROTON)
llm_tools=(RAINFALL Loopy)
all_tools=("${legacy_tools[@]}" "${llm_tools[@]}")
requested=()
contains() { local needle="$1" item; shift; for item in "$@"; do [[ "$item" == "$needle" ]] && return 0; done; return 1; }
die() { echo "$*" >&2; exit 2; }
usage() {
    echo 'Usage: bash run_baselines.sh [--tools All | --tools TOOL[:COUNT] ...]'
    echo "Tools: All ${all_tools[*]}"
    echo 'Explicit tools execute in the exact order supplied; COUNT defaults to 1.'
    echo 'Repeated tool entries are allowed. Each run gets a new, independent TOOL_RunN.'
    echo 'All or no --tools: one run per tool in the order listed above.'
    echo 'Example: --tools PROTON:2 RAINFALL:3'
    echo 'Example: --tools PROTON RAINFALL PROTON RAINFALL:2'
}
seen_tools=0
while (( $# )); do
    case "$1" in
        --help|-h) usage; exit 0 ;;
        --tools)
            (( seen_tools == 0 )) || die 'Use --tools only once.'
            seen_tools=1
            shift
            while (( $# )) && [[ "$1" != --* ]]; do
                if [[ "${1,,}" == all ]]; then
                    (( ${#requested[@]} == 0 )) || die 'All must be the only tool after --tools.'
                    shift
                    if (( $# )) && [[ "$1" != --* ]]; then die 'All must be the only tool after --tools.'; fi
                    for tool in "${all_tools[@]}"; do requested+=("$tool:1"); done
                    break
                fi
                [[ "$1" =~ ^([A-Za-z0-9]+)(:([1-9][0-9]{0,3}))?$ ]] || die "Invalid tool or count: $1 (use TOOL[:COUNT], count 1-9999)."
                tool="${BASH_REMATCH[1]}"; count="${BASH_REMATCH[3]:-1}"
                contains "$tool" "${all_tools[@]}" || die "Unknown tool: $tool"
                requested+=("$tool:$count"); shift
            done
            (( ${#requested[@]} )) || die 'Specify at least one tool after --tools.' ;;
        *) die "Unknown argument: $1. See --help." ;;
    esac
done
if (( ${#requested[@]} == 0 )); then
    for tool in "${all_tools[@]}"; do requested+=("$tool:1"); done
fi
baselines_directory="$root_directory/baselines"
benchmarks_directory="$root_directory/benchmarks"
[[ -d "$benchmarks_directory" ]] || die "Missing benchmark directory: $benchmarks_directory"
python3 -c 'import openpyxl' >/dev/null 2>&1 || die 'Python package openpyxl is required.'
# A single input selection for both groups. Validate before touching output.
benchmark_list="$(python3 - "$benchmarks_directory" <<'PY_BENCHMARKS'
from pathlib import Path
import sys
root = Path(sys.argv[1])
for path in sorted(root.rglob('*.c')):
    relative = path.relative_to(root)
    if path.is_file() and 'generated' not in relative.parts:
        print(relative.as_posix())
PY_BENCHMARKS
)" || exit $?
[[ -n "$benchmark_list" ]] || die 'No benchmarks selected.'
results_directory="$root_directory/results_baselines"
excel_file="$root_directory/results_baselines.xlsx"

# Prevent concurrent runners from writing the shared workbook or allocating the same run.
mkdir -p "$results_directory" || exit 1
command -v flock >/dev/null || die 'flock is required (util-linux).'
exec 9>"$results_directory/.runner.lock" || exit 1
flock -n 9 || die 'Another baseline runner is active for this project.'

# Allocate names monotonically, considering both sheets and folders. Legacy
# unnumbered results are deliberately not relabeled or overwritten.
plan="$(python3 - "$results_directory" "$excel_file" "${requested[@]}" <<'PY_PLAN'
import re, sys
from pathlib import Path
from openpyxl import load_workbook
results, excel = map(Path, sys.argv[1:3])
names = {p.name.casefold() for p in results.iterdir()}
if excel.exists():
    wb = load_workbook(excel, read_only=True)
    names.update(n.casefold() for n in wb.sheetnames)
    wb.close()
for spec in sys.argv[3:]:
    tool, count = spec.split(':')
    pattern = re.compile(re.escape(tool.casefold()) + r'_run([0-9]+)$')
    n = max((int(m.group(1)) for name in names if (m := pattern.fullmatch(name))), default=0)
    for _ in range(int(count)):
        n += 1
        label = f'{tool}_Run{n}'
        if len(label) > 31:
            raise SystemExit('Excel sheet name too long: ' + label)
        names.add(label.casefold())
        print(f'{tool}:{label}')
PY_PLAN
)" || exit 1
mapfile -t schedule <<< "$plan"
printf 'Execution order:\n'
for task in "${schedule[@]}"; do printf '  %s\n' "${task#*:}"; done

# Prepare just the next run; never delete an existing sheet or directory.
prepare_results() {
    python3 - "$results_directory" "$excel_file" "$benchmarks_directory" "$1" <<'PY_RESULTS'
import shutil
import sys
from pathlib import Path
from openpyxl import Workbook, load_workbook
from openpyxl.styles import Alignment, Font, PatternFill

results, excel, benchmarks = map(Path, sys.argv[1:4])
label = sys.argv[4]
if excel.exists():
    wb = load_workbook(excel)
else:
    wb = Workbook()
    wb.remove(wb.active)
destination = results / label
if any(n.casefold() == label.casefold() for n in wb.sheetnames) or destination.exists() or destination.is_symlink():
    raise SystemExit('Refusing to overwrite existing run: ' + label)
ws = wb.create_sheet(label)
ws.append(["Program", "Output", "Runtime (ms)"])
for cell in ws[1]:
    cell.font = Font(bold=True, color="FFFFFF")
    cell.fill = PatternFill("solid", fgColor="1F4E78")
    cell.alignment = Alignment(horizontal="center")
ws.freeze_panes = "A2"
ws.column_dimensions["A"].width = 70
ws.column_dimensions["B"].width = 100
ws.column_dimensions["C"].width = 18
shutil.copytree(benchmarks, destination)
temp = excel.with_name(excel.stem + ".tmp.xlsx")
wb.save(temp)
temp.replace(excel)
PY_RESULTS
}

# Share one server across consecutive local-LLM runs, never across a legacy run.
# The subshell owns this server and stops it on exit.
run_selected_llm() (
    local task tool label first_label="${1#*:}"
    (( $# )) || exit 0
    local model_dir="$root_directory/models/gpt-oss-20b"
    local vllm="$root_directory/.venv/bin/vllm"
    local server_pid="" server_log started
    [[ -x "$vllm" && -f "$model_dir/config.json" ]] || die 'Install Nexus with --models gpt-oss-20b first.'
    for task in "$@"; do
        tool="${task%%:*}"
        docker image inspect "nexus-${tool,,}:local" >/dev/null 2>&1 || die "Install $tool first."
    done
    python3 - <<'PY_PORT' || die 'Port 8000 is unavailable. Stop the other server before running these baselines.'
import socket
with socket.socket() as s:
    s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    s.bind(('127.0.0.1', 8000))
PY_PORT
    mkdir -p "$results_directory" || exit 1
    server_log="$results_directory/vllm_${first_label}.log"
    stop_server() {
        if [[ -n "$server_pid" ]]; then
            kill "$server_pid" 2>/dev/null || true
            wait "$server_pid" 2>/dev/null || true
        fi
    }
    trap stop_server EXIT
    trap 'exit 130' INT
    trap 'exit 143' TERM
    export NEXUS_LLM_BASE_URL=http://127.0.0.1:8000/v1 NEXUS_LLM_MODEL=gpt-oss-20b
    echo "Starting GPT-OSS-20B; log: $server_log"
    VLLM_USE_FLASHINFER_SAMPLER=0 "$vllm" serve "$model_dir" \
        --served-model-name gpt-oss-20b --host 127.0.0.1 --port 8000 \
        --reasoning-parser openai_gptoss > "$server_log" 2>&1 9>&- &
    server_pid=$!
    started=$SECONDS
    while true; do
        kill -0 "$server_pid" 2>/dev/null || die "vLLM failed to start: $server_log"
        if python3 - <<'PY_READY'
import json, urllib.request
try:
    with urllib.request.urlopen('http://127.0.0.1:8000/v1/models', timeout=5) as r:
        assert 'gpt-oss-20b' in {m['id'] for m in json.load(r)['data']}
except Exception:
    raise SystemExit(1)
PY_READY
        then break; fi
        (( SECONDS - started < 900 )) || die "vLLM startup timeout: $server_log"
        sleep 5
    done
    for task in "$@"; do
        tool="${task%%:*}"; label="${task#*:}"
        prepare_results "$label" || exit 1
        python3 "$baselines_directory/common/run_suite.py" "$tool" "$label" <<< "$benchmark_list" || exit $?
    done
)
selected() { [[ "$1" == "$current_tool" ]]; }

timeout=600

coar_image="coar:svcomp"
athena_image="$coar_image"
athena_configuration="${ATHENA_CONFIGURATION:-athena_termcomp.json}"
muval_image="$coar_image"
proton_image="proton"
uautomizer_image="uautomizer"
aprove_image="aprove"
cpachecker_image="cpachecker"
twols_image="2ls"

update_excel() {
    relative_path="$1"
    python3 - "$results_directory" "$excel_file" "$relative_path" "$2" "$3" <<'PY'
import re
import sys
from pathlib import Path
from openpyxl import load_workbook
from openpyxl.styles import Alignment

results = Path(sys.argv[1])
excel_file = Path(sys.argv[2])
relative_path = Path(sys.argv[3])

baseline, label = sys.argv[4:6]

def parse_result(baseline, text):
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    if any(line.upper() == "TIMEOUT" for line in lines):
        return "TIMEOUT"
    if baseline == "Athena":
        pattern = re.compile(r"^(YES|NO|MAYBE|TIMEOUT|ERROR)$", re.I)
        for line in reversed(lines):
            if pattern.fullmatch(line):
                return line
        return "ERROR"
    if baseline == "MuVal":
        pattern = re.compile(r"^(YES|NO|MAYBE|TIMEOUT|ERROR)$", re.I)
        for line in reversed(lines):
            if pattern.fullmatch(line):
                return line.upper()
        return "ERROR"
    if baseline == "PROTON":
        pattern = re.compile(r"^(TRUE|FALSE\(termination\)|INCONCLUSIVE|Terminated|INTERNAL-ERROR)$", re.I)
        for line in reversed(lines):
            if pattern.fullmatch(line):
                return line
        return "ERROR"
    if baseline == "UAutomizer":
        result = ""
        for i in range(len(lines) - 1, -1, -1):
            if lines[i].startswith("Result:") and i + 1 < len(lines):
                result = lines[i + 1]
                break
        if result == "FALSE(TERM)":
            result = "FALSE"
        if not result or "ERROR" in result:
            result = "Error"
        return result
    if baseline == "AProVE":
        pattern = re.compile(r"^(YES|NO|MAYBE|TIMEOUT|ERROR)$", re.I)
        for line in lines:
            if pattern.fullmatch(line):
                return line
        return "ERROR"
    if baseline == "CPAchecker":
        pattern = re.compile(r"Verification result:\s*([^.,]+)[.,]", re.I)
        for line in reversed(lines):
            match = pattern.search(line)
            if match:
                return match.group(1).strip()
        return "ERROR"
    if baseline == "2LS":
        pattern = re.compile(r"\[main\]:\s*([A-Za-z]+)", re.I)
        for line in reversed(lines):
            match = pattern.search(line)
            if match:
                return match.group(1)
        return "error"
    return "ERROR"

def parse_runtime(text):
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    for line in reversed(lines):
        if "Runtime:" in line:
            match = re.search(r"([0-9]+)", line)
            if match:
                return int(match.group(1))
            break
    return None

wb = load_workbook(excel_file)

ws = wb[label]
output_file = results / label / relative_path.parent / f"{relative_path.stem}.txt"
if output_file.exists():
    text = output_file.read_text(encoding="utf-8", errors="replace")
    output = parse_result(baseline, text)
    runtime = parse_runtime(text)
else:
    output = "MISSING OUTPUT"
    runtime = None
ws.append([relative_path.as_posix(), output, runtime])
row = ws.max_row
ws.cell(row, 1).alignment = Alignment(vertical="top")
ws.cell(row, 2).alignment = Alignment(vertical="top")
ws.cell(row, 3).alignment = Alignment(vertical="top")

temp = excel_file.with_name(excel_file.stem + ".tmp.xlsx")
wb.save(temp)
temp.replace(excel_file)
print(f"Result: {output}")
print(f"Runtime: {runtime} milliseconds" if runtime is not None else "Runtime: N/A")
PY
}

run_legacy() {
local current_tool="$1" current_label="$2"
prepare_results "$current_label" || exit 1
while IFS= read -r relative_path; do
    relative_directory="$(dirname "$relative_path")"
    filename="$(basename "$relative_path")"
    stem="${filename%.c}"

    printf '%s is running on %s...\n' "$current_label" "$relative_path"

    if selected Athena; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm --platform linux/amd64 \
        -v "$result_directory:/inputs:ro" \
        -w /opt/coar \
        --entrypoint /bin/bash \
        "$athena_image" -c '
            set -e
            python3 - "/opt/coar/config/solver/$3" /tmp/focustnt_athena.json <<"PY"
import json, sys

with open(sys.argv[1]) as f:
    config = json.load(f)
config[1]["clang"] = "/opt/coar/bin/llvm-19.1.7/bin/clang-19"
config[1]["framac_share"] = "/opt/coar/share/frama-c"
with open(sys.argv[2], "w") as f:
    json.dump(config, f)
PY
            exec timeout -k 5s "${1}s" \
                /opt/coar/bin/coar \
                -c /tmp/focustnt_athena.json \
                -p cterm --c-data-model LP64 \
                "/inputs/$2"
        ' _ "$timeout" "$filename" "$athena_configuration" > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]]; then
        printf '\nTIMEOUT\n' >> "$output_file"
    elif [[ $exit_code -ne 0 ]]; then
        printf '\nERROR\n' >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected MuVal; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm --platform linux/amd64 \
        -v "$result_directory:/inputs" \
        -w /opt/coar \
        -e LC_ALL=C \
        --entrypoint /usr/bin/timeout \
        "$muval_image" \
        --verbose -k 5s "${timeout}s" /bin/bash -c '
            set -Eeuo pipefail
            llvm_bin=/opt/coar/bin/llvm-3.6.2/bin
            export PATH="$llvm_bin:$PATH"
            work_directory=$(mktemp -d)
            # Compile the original C input, without Ptr2Arr or Athena.
            "$llvm_bin/clang" -Wall -Wextra -m64 -c -emit-llvm -O0 \
                "$1" -o "$work_directory/input.bc"
            "$llvm_bin/opt" -mem2reg -tailcallelim \
                "$work_directory/input.bc" -o "$work_directory/input_opt.bc"
            (
                cd "$work_directory"
                /opt/coar/bin/llvm2kittel --no-slicing --eager-inline --t2 \
                    input_opt.bc > input.t2
            )
            test -s "$work_directory/input.t2"
            # Preserve the generated T2 next to the copied benchmark.
            cp "$work_directory/input.t2" "$2"
            exec /opt/coar/bin/coar \
                -c config/solver/muval_yesno.json \
                -p ltsterm "$work_directory/input.t2"
        ' _ "/inputs/$filename" "/inputs/${stem}.t2" > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]] || { [[ $exit_code -eq 137 ]] && grep -q '^timeout: sending signal' "$output_file"; }; then
        printf '\nTIMEOUT\n' >> "$output_file"
    elif [[ $exit_code -ne 0 ]]; then
        printf '\nERROR\n' >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected UAutomizer; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm \
        -v "$baselines_directory:/BASELINE_DIR" \
        -v "$result_directory:/FILES_DIR" \
        -w /opt/uautomizer/UAutomizer-linux \
        "$uautomizer_image" \
        /bin/bash -c "
            timeout $timeout \
                python3 ./Ultimate.py \
                --spec /BASELINE_DIR/UAutomizer/termination.prp \
                --file '/FILES_DIR/$filename' \
                --architecture 64bit
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected AProVE; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm --platform linux/amd64 \
        --entrypoint /bin/bash \
        -v "$result_directory:/liveness_analysis" \
        "$aprove_image" \
        -c "
            cd /liveness_analysis &&
            timeout $timeout \
                /aprove/AProVE.sh \
                -m wst \
                --bit-width 64 \
                '$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected CPAchecker; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm \
        --entrypoint /bin/bash \
        -v "$result_directory:/liveness_analysis" \
        "$cpachecker_image" \
        -c "
            cd /liveness_analysis &&
            timeout $timeout \
                /cpachecker/scripts/cpa.sh \
                --config /cpachecker/config/terminationAnalysis.properties \
                --preprocess \
                --heap 10000M \
                --64 \
                --stats \
                '$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected 2LS; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm \
        -v "$result_directory:/liveness_analysis" \
        "$twols_image" \
        /bin/bash -c "
            cd /liveness_analysis &&
            timeout $timeout \
                /root/2ls/src/2ls/2ls \
                --graphml-witness '${filename}.witness.graphml' \
                --termination \
                --64 \
                '$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected PROTON; then
    result_directory="$results_directory/$current_label/$relative_directory"
    output_file="$result_directory/${stem}.txt"
    start_time=$(date +%s%N)
    docker run --rm --platform linux/amd64 \
        -v "$result_directory:/WORK" \
        -w /opt/term/proton \
        "$proton_image" \
        bash -lc "
            timeout $timeout ./proton --64 \
                --propertyFile /opt/term/proton/termination.prp \
                --graphml-witness 'witness.graphml' \
                '/WORK/$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    update_excel "$relative_path" "$current_tool" "$current_label" || exit 1
    printf 'Excel updated.\n\n'
done <<< "$benchmark_list"
}

# Dispatch runs in CLI order. Batch only consecutive LLM runs to avoid
# unnecessary model reloads, while retaining independent sheets and artifacts.
i=0
while (( i < ${#schedule[@]} )); do
    task="${schedule[i]}"
    tool="${task%%:*}"
    if contains "$tool" "${llm_tools[@]}"; then
        batch=()
        while (( i < ${#schedule[@]} )); do
            task="${schedule[i]}"
            contains "${task%%:*}" "${llm_tools[@]}" || break
            batch+=("$task")
            (( i+=1 ))
        done
        run_selected_llm "${batch[@]}" || exit $?
    else
        run_legacy "$tool" "${task#*:}" || exit $?
        (( i+=1 ))
    fi
done
echo "Results: $results_directory"
echo "Excel: $excel_file"
