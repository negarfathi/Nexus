#!/bin/bash
set -Eeuo pipefail

root_directory="$(cd "$(dirname "$0")" && pwd)"
baselines_directory="$root_directory/baselines"
all_tools=(Athena MuVal UAutomizer AProVE CPAchecker 2LS PROTON RAINFALL Loopy)
requested=()
contains() { local needle="$1" item; shift; for item in "$@"; do [[ "$item" == "$needle" ]] && return 0; done; return 1; }
die() { echo "$*" >&2; exit 2; }
usage() {
    echo 'Usage: bash install_baselines.sh [--tools All | --tools TOOL ...]'
    echo "Tools: All ${all_tools[*]}"
    echo '--tools All or no --tools: install all tools. Athena and MuVal share the CoAR installer.'
}
while (( $# )); do
    case "$1" in
        --help|-h) usage; exit 0 ;;
        --tools)
            (( ${#requested[@]} == 0 )) || die 'Use --tools only once.'
            shift
            while (( $# )) && [[ "$1" != --* ]]; do
                if [[ "${1,,}" == all ]]; then
                    (( ${#requested[@]} == 0 )) || die 'All must be the only tool after --tools.'
                    shift
                    if (( $# )) && [[ "$1" != --* ]]; then die 'All must be the only tool after --tools.'; fi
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
printf 'Selected tools: %s\n' "${requested[*]}"
for installer in "${installers[@]}"; do
    echo "Installing $installer..."
    bash "$baselines_directory/$installer/install_$installer.sh"
done
echo 'All selected baseline installers completed successfully.'
