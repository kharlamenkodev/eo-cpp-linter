FROM ubuntu:24.04

ARG LLVM_VERSION=18

RUN apt-get update \
  && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    ca-certificates \
    clang-${LLVM_VERSION} \
    clang-tidy-${LLVM_VERSION} \
    cmake \
    g++ \
    git \
    libclang-${LLVM_VERSION}-dev \
    libclang-cpp${LLVM_VERSION}-dev \
    libclang-rt-${LLVM_VERSION}-dev \
    libclang-common-${LLVM_VERSION}-dev \
    libllvm${LLVM_VERSION} \
    llvm-${LLVM_VERSION} \
    llvm-${LLVM_VERSION}-dev \
    llvm-${LLVM_VERSION}-tools \
    ninja-build \
    python3 \
  && ln -sf /usr/bin/clang-${LLVM_VERSION} /usr/local/bin/clang \
  && ln -sf /usr/bin/clang++-${LLVM_VERSION} /usr/local/bin/clang++ \
  && ln -sf /usr/bin/clang-tidy-${LLVM_VERSION} /usr/local/bin/clang-tidy \
  && ln -sf /usr/bin/llvm-config-${LLVM_VERSION} /usr/local/bin/llvm-config \
  && rm -rf /var/lib/apt/lists/*
