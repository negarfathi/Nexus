#!/bin/bash
set -Eeuo pipefail

root_directory="$(cd "$(dirname "$0")" && pwd)"
baselines_directory="$root_directory/baselines"
all_tools=(Athena MuVal UAutomizer AProVE CPAchecker 2LS PROTON RAINFALL Loopy)
requested=()
contains() { local needle="$1" item; shift; for item in "$@"; do [[ "$item" == "$needle" ]] && return 0; done; return 1; }
die() { echo "$*" >&2; exit 2; }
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

usage() {
    echo 'Usage: bash install_baselines.sh [--tools all | --tools TOOL ...]'
    echo "Tools: all ${all_tools[*]}"
    echo '--tools all or no --tools: install all tools. Athena and MuVal share the CoAR installer.'
}
while (( $# )); do
    case "$1" in
        --help|-h) usage; exit 0 ;;
        --tools)
            (( ${#requested[@]} == 0 )) || die 'Use --tools only once.'
            shift
            while (( $# )) && [[ "$1" != --* ]]; do
                if [[ "$1" == all ]]; then
                    (( ${#requested[@]} == 0 )) || die 'all must be the only tool after --tools.'
                    shift
                    if (( $# )) && [[ "$1" != --* ]]; then die 'all must be the only tool after --tools.'; fi
                    requested=("${all_tools[@]}")
                    break
                fi
                contains "$1" "${all_tools[@]}" || die "Unknown tool: $1"
                if contains "$1" "${requested[@]}"; then die "Duplicate tool: $1"; fi
                requested+=("$1"); shift
            done
            (( ${#requested[@]} )) || die 'Specify at least one tool after --tools.' ;;
        *) die "Unknown argument: $1. See --help." ;;
    esac
done
if (( ${#requested[@]} == 0 )); then requested=("${all_tools[@]}"); fi
installers=()
# Validate the whole request before invoking any installer; install CoAR once.
for tool in "${requested[@]}"; do
    case "$tool" in Athena|MuVal) installer=CoAR ;; *) installer="$tool" ;; esac
    if ! contains "$installer" "${installers[@]}"; then installers+=("$installer"); fi
done
for installer in "${installers[@]}"; do
    [[ -f "$baselines_directory/$installer/install_$installer.sh" ]] || die "Missing installer: $installer"
done
command -v docker >/dev/null || die 'Docker is required; install Docker Engine and buildx first.'
docker info >/dev/null || die 'Docker daemon unavailable.'
command -v flock >/dev/null || die 'flock required.'
exec 8>>"$HOME/.nexus-unified-serial.lock"
flock -n 8 || die 'Another Nexus controller is active.'
exec 9>>"$root_directory/.controller.lock"
flock -n 9 || die 'Another project controller is active.'
echo "Installing Baselines"
start_install_log baselines
prepare_controller() {
    if [[ ! -x "$root_directory/.serial-venv/bin/python" ]]; then
        python3 -m venv "$root_directory/.serial-venv"
    fi
    "$root_directory/.serial-venv/bin/python" -m pip install 'openpyxl>=3.1,<4'
}
run_step "Python controller dependencies" prepare_controller
i=0
for installer in "${installers[@]}"; do
    i=$((i+1))
    label="$installer"
    if [[ "$installer" == CoAR ]]; then
        label=""
        for tool in "${requested[@]}"; do
            if [[ "$tool" == Athena || "$tool" == MuVal ]]; then
                label="${label:+$label / }$tool"
            fi
        done
    fi
    run_step "[$i/${#installers[@]}] $label" bash "$baselines_directory/$installer/install_$installer.sh"
done
echo "Installation completed successfully."
