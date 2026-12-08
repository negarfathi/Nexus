#!/usr/bin/env bash
set -Eeuo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT
git clone https://github.com/iscas-versys/RAINFALL.git "$work/upstream"
git -C "$work/upstream" rev-parse HEAD > "$here/upstream-commit.txt"
cp "$here/Dockerfile" "$here/local_entry.py" "$here/../common/local_llm.py" "$work/"
docker buildx build --platform linux/amd64 -t nexus-rainfall:local --load "$work"
docker run --rm nexus-rainfall:local python -c 'import main; assert callable(main.process_c_files)'
