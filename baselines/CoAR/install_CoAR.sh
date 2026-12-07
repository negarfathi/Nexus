#!/usr/bin/env bash

set -Eeuo pipefail

check_coar() {
    docker run --rm --platform linux/amd64 \
        -w /opt/coar --entrypoint /bin/bash coar:svcomp -c '
            set -e
            test -x /opt/coar/bin/coar
            test -x /opt/coar/bin/ptr2arr_fc
            test -d /opt/coar/share/frama-c
            test -x /opt/coar/bin/llvm-19.1.7/bin/clang-19
            test -x /opt/coar/bin/llvm2kittel
            test -r config/solver/athena_termcomp.json
            test -r config/solver/muval_yesno.json
            /opt/coar/bin/llvm-3.6.2/bin/clang --version
            /opt/coar/bin/llvm-3.6.2/bin/opt --version
        '
}

if [[ "${1:-}" == "--check-only" ]]; then
    check_coar
    echo "Shared CoAR image checked for Athena and MuVal."
    exit 0
fi

echo "Installing CoAR (Athena and MuVal)..."

script_directory="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source_directory="$script_directory/coar"

if [[ ! -d "$source_directory" ]]; then
    git clone --depth 1 https://github.com/hiroshi-unno/coar.git "$source_directory"
else
    git -C "$source_directory" pull --ff-only
fi

git -C "$source_directory" submodule update --init --recursive -- script/llvm2kittel_route/llvm2kittel script/svcomp/sv-witness

cd "$source_directory"

docker buildx build \
    --platform linux/amd64 \
    --progress=plain \
    -f Dockerfile \
    -t coar:latest \
    --load .

docker buildx build \
    --platform linux/amd64 \
    --progress=plain \
    -f script/svcomp/Dockerfile \
    -t coar:svcomp \
    --load .

check_coar
echo "CoAR Docker images built successfully (Athena and MuVal)."