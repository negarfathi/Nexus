FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends bash ca-certificates cmake make gcc g++ git wget curl tar xz-utils unzip libboost-all-dev libtinfo5 python3 python3-venv openjdk-21-jre-headless && rm -rf /var/lib/apt/lists/*
COPY upstream /opt/RAINFALL
WORKDIR /opt/RAINFALL
RUN mkdir -p /job llvm/lib llvm/bin llvm/veri-clang/test/bin && bash scripts/requires/get_llvm.sh && bash scripts/install/install_veri-clang.sh
RUN python3 -m venv /opt/rainfall-env && /opt/rainfall-env/bin/pip install requests pycparser clang==12.0.1 && ln -sf libclang.so.12 clang+llvm/lib/libclang-12.so
RUN mkdir -p /opt/ultimate && cd /opt/ultimate && wget -q https://github.com/ultimate-pa/ultimate/releases/download/v0.3.1/UltimateAutomizer-linux.zip && unzip -q UltimateAutomizer-linux.zip && rm UltimateAutomizer-linux.zip
ENV PATH=/opt/rainfall-env/bin:/opt/RAINFALL/clang+llvm/bin:/opt/RAINFALL/llvm/bin:/opt/ultimate/UAutomizer-linux:$PATH
ENV LD_LIBRARY_PATH=/opt/RAINFALL/clang+llvm/lib LLVM_COMPILER=clang ASAN_OPTIONS=detect_leaks=0 VERI_LIB_PATH=/opt/RAINFALL/llvm/ ROOT_DIR=/opt/RAINFALL
COPY local_entry.py local_llm.py /opt/RAINFALL/
