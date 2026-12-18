# syntax=docker/dockerfile:1

FROM debian:bookworm-slim AS toolchain
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
    && rm -rf /var/lib/apt/lists/*

FROM toolchain AS builder
ARG BUILD_TYPE=Release
ARG BUILD_SHARED_LIBS=OFF
ARG ENABLE_MEMORYLEAKWARN=ON
ARG CXX_FLAGS="-Wall -Wextra -Wpedantic -Werror"

WORKDIR /src
COPY CMakeLists.txt CppUnitLiteConfig.h.in LICENSE ./
COPY cmake ./cmake
COPY include ./include
COPY src ./src
COPY light ./light
COPY example ./example
COPY tests ./tests

RUN cmake -S . -B build \
        -DCMAKE_BUILD_TYPE="${BUILD_TYPE}" \
        -DCMAKE_INSTALL_PREFIX=/usr/local \
        -DBUILD_SHARED_LIBS="${BUILD_SHARED_LIBS}" \
        -DENABLE_MEMORYLEAKWARN="${ENABLE_MEMORYLEAKWARN}" \
        -DCMAKE_CXX_FLAGS="${CXX_FLAGS}" \
    && cmake --build build --parallel "$(nproc)" \
    && ctest --test-dir build --output-on-failure --timeout 30 \
    && DESTDIR=/staging cmake --install build

FROM toolchain AS dev
COPY --from=builder /staging/usr/local/ /usr/local/
RUN ldconfig
WORKDIR /workspace
CMD ["/bin/bash"]

FROM debian:bookworm-slim AS runtime
COPY --from=builder /staging/usr/local/ /usr/local/
COPY --from=builder /src/build/example/DequeTest /usr/local/bin/DequeTest
COPY --from=builder /src/build/example/DequeLightTest /usr/local/bin/DequeLightTest
RUN ldconfig \
    && useradd --system --no-create-home --shell /usr/sbin/nologin appuser
USER appuser
ENTRYPOINT ["DequeTest"]
CMD ["-v"]
