FROM ubuntu:24.04 AS builder

ARG LLVM_VERSION=18

RUN apt-get update \
  && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    ca-certificates \
    clang-${LLVM_VERSION} \
    clang-tidy-${LLVM_VERSION} \
    cmake \
    g++ \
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
  && rm -rf /var/lib/apt/lists/*

WORKDIR /work
COPY . .

RUN cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  && cmake --build build \
  && ctest --test-dir build --output-on-failure

FROM ubuntu:24.04 AS runtime

ARG LLVM_VERSION=18
ARG IMAGE_VERSION=0.1.0
ARG IMAGE_SOURCE=https://github.com/your-org/eo-cpp-linter

LABEL org.opencontainers.image.title="EO C++ Linter" \
      org.opencontainers.image.description="clang-tidy checks for a practical subset of Elegant Objects rules" \
      org.opencontainers.image.version="${IMAGE_VERSION}" \
      org.opencontainers.image.source="${IMAGE_SOURCE}" \
      org.opencontainers.image.licenses="NOASSERTION"

RUN apt-get update \
  && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    ca-certificates \
    clang-tidy-${LLVM_VERSION} \
  && rm -rf /var/lib/apt/lists/*

RUN mkdir -p /opt/eo-cpp-linter/lib /opt/eo-cpp-linter/share

COPY --from=builder /work/build/src/eo/EoTidyModule.so /opt/eo-cpp-linter/lib/EoTidyModule.so
COPY .clang-tidy README.md /opt/eo-cpp-linter/share/
COPY docker/entrypoint.sh /usr/local/bin/eo-cpp-linter

RUN chmod 0755 /usr/local/bin/eo-cpp-linter

WORKDIR /src
ENTRYPOINT ["eo-cpp-linter"]
