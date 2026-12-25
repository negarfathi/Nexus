#!/bin/bash
# Internal one-benchmark dispatch used by runner.py.
if [[ "${1:-}" == "--internal-classical" ]]; then
    shift
# Internal single-benchmark classical baseline commands, adapted from original run_baselines.sh.
set -u
current_tool="$1"; result_directory="$2"; filename="$3"; timeout="$4"
baselines_directory="$5"; image_id="$6"; container_name="$7"; owner="$8"
output_file="$9"
stem="${filename%.c}"
athena_configuration="${ATHENA_CONFIGURATION:-athena_termcomp.json}"
selected() { [[ "$1" == "$current_tool" ]]; }
    if selected Athena; then
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" --platform linux/amd64 \
        -v "$result_directory:/inputs:ro" \
        -w /opt/coar \
        --entrypoint /bin/bash \
        "$image_id" -c '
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
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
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
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" --platform linux/amd64 \
        -v "$result_directory:/inputs" \
        -w /opt/coar \
        -e LC_ALL=C \
        --entrypoint /usr/bin/timeout \
        "$image_id" \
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
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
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
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" \
        -v "$baselines_directory:/BASELINE_DIR" \
        -v "$result_directory:/FILES_DIR" \
        -w /opt/uautomizer/UAutomizer-linux \
        "$image_id" \
        /bin/bash -c "
            timeout -k 5s $timeout \
                python3 ./Ultimate.py \
                --spec /BASELINE_DIR/UAutomizer/termination.prp \
                --file '/FILES_DIR/$filename' \
                --architecture 64bit
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected AProVE; then
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" --platform linux/amd64 \
        --entrypoint /bin/bash \
        -v "$result_directory:/liveness_analysis" \
        "$image_id" \
        -c "
            cd /liveness_analysis &&
            timeout -k 5s $timeout \
                /aprove/AProVE.sh \
                -m wst \
                --bit-width 64 \
                '$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected CPAchecker; then
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" \
        --entrypoint /bin/bash \
        -v "$result_directory:/liveness_analysis" \
        "$image_id" \
        -c "
            cd /liveness_analysis &&
            timeout -k 5s $timeout \
                /cpachecker/scripts/cpa.sh \
                --config /cpachecker/config/terminationAnalysis.properties \
                --preprocess \
                --heap 10000M \
                --64 \
                --stats \
                '$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected 2LS; then
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" \
        -v "$result_directory:/liveness_analysis" \
        "$image_id" \
        /bin/bash -c "
            cd /liveness_analysis &&
            timeout -k 5s $timeout \
                /root/2ls/src/2ls/2ls \
                --graphml-witness '${filename}.witness.graphml' \
                --termination \
                --64 \
                '$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi

    if selected PROTON; then
    start_time=$(date +%s%N)
    docker run --rm --name "$container_name" --label "nexus.serial.owner=$owner" --platform linux/amd64 \
        -v "$result_directory:/WORK" \
        -w /opt/term/proton \
        "$image_id" \
        bash -lc "
            timeout -k 5s $timeout ./proton --64 \
                --propertyFile /opt/term/proton/termination.prp \
                --graphml-witness 'witness.graphml' \
                '/WORK/$filename'
        " > "$output_file" 2>&1
    exit_code=$?
    if [[ $exit_code -eq 125 || $exit_code -eq 126 || $exit_code -eq 127 ]]; then exit "$exit_code"; fi
    if [[ $exit_code -eq 124 ]]; then
        echo "TIMEOUT" >> "$output_file"
    fi
    end_time=$(date +%s%N)
    elapsed_time=$(((end_time - start_time) / 1000000))
    echo "Runtime: $elapsed_time milliseconds" >> "$output_file"
    fi


exit 0
fi

# Public command entry point
set -euo pipefail
root="$(cd "$(dirname "$0")" && pwd -P)"
py="$root/.serial-venv/bin/python"
[[ -x "$py" ]] || py="$root/.venv/bin/python"
[[ -x "$py" ]] || py=python3
exec "$py" -u "$root/runner.py" baselines "$@"
