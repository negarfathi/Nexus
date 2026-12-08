#!/usr/bin/env bash
set -Eeuo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
work="$(mktemp -d)"; trap 'rm -rf "$work"' EXIT
# Use the authors' Dockerfile and parser build.
git clone --recursive https://github.com/microsoft/loop-invariant-gen-experiments.git "$work/upstream"
git -C "$work/upstream" rev-parse HEAD > "$here/upstream-commit.txt"
# Keep Miniconda's base Python intact; create an isolated Loopy environment.
# PATH applies to later Docker build steps and the final runtime image.
dockerfile="$work/upstream/src/Dockerfile"
grep -Fxq 'RUN conda install -c conda-forge python=3.11' "$dockerfile" || {
    echo 'Unexpected upstream Dockerfile: check Conda installation command.' >&2
    exit 1
}
sed -i 's|^RUN conda install -c conda-forge python=3\.11$|RUN conda create -y --override-channels -c conda-forge -n loopy python=3.11 pip\nENV PATH=/home/user/miniconda3/envs/loopy/bin:$PATH\nRUN python --version \&\& python -m pip --version|' "$dockerfile"
# Preserve the upstream gitlink's ABI-14 C grammar instead of cloning HEAD.
grammar="$work/upstream/src/tree_sitter_lib/vendor/tree-sitter-c"
grep -Fxq '#define LANGUAGE_VERSION 14' "$grammar/src/parser.c" || {
    echo 'Unexpected Tree-sitter C grammar ABI; expected 14.' >&2
    exit 1
}
grep -Fxq 'RUN rm -rf tree_sitter_lib/vendor/tree-sitter-c' "$dockerfile"
grep -Fxq 'RUN git clone https://github.com/tree-sitter/tree-sitter-c.git tree_sitter_lib/vendor/tree-sitter-c' "$dockerfile"
sed -i '/^RUN rm -rf tree_sitter_lib\/vendor\/tree-sitter-c$/d; /^RUN git clone https:\/\/github.com\/tree-sitter\/tree-sitter-c.git tree_sitter_lib\/vendor\/tree-sitter-c$/d' "$dockerfile"
docker buildx build --platform linux/amd64 --build-arg USER_ID=1000 --build-arg GROUP_ID=1000 -t nexus-loopy-base:local --load "$work/upstream/src"
cp -r "$work/upstream/templates" "$work/"
cp "$here/local_entry.py" "$here/../common/local_llm.py" "$work/"
cat > "$work/Dockerfile" <<'DOCKER'
FROM nexus-loopy-base:local
USER root
COPY templates /home/user/templates
COPY local_entry.py local_llm.py /home/user/src/
RUN mkdir -p /job && rm -rf /home/user/logs && ln -s /job/loopy-logs /home/user/logs
WORKDIR /home/user/src
DOCKER
docker buildx build --platform linux/amd64 -t nexus-loopy:local --load "$work"
docker run --rm nexus-loopy:local python -c 'import llm_api_client, loopy; assert callable(loopy.Loopy.termination_analysis); from tree_sitter import Language, Parser; p = Parser(); p.set_language(Language("tree_sitter_lib/build/c-tree-sitter.so", "c")); assert not p.parse(b"int main(void) { return 0; }").root_node.has_error'

# Exercise the actual variant-extraction path in the installed image.
docker run --rm nexus-loopy:local python -c 'from local_entry import check_compatibility; check_compatibility(); print("Loopy variant extraction smoke test passed")'
