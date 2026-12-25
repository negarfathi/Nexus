#!/bin/bash
set -euo pipefail
root="$(cd "$(dirname "$0")" && pwd -P)"
py="$root/.serial-venv/bin/python"
[[ -x "$py" ]] || py="$root/.venv/bin/python"
[[ -x "$py" ]] || py=python3
exec "$py" -u "$root/runner.py" nexus "$@"
