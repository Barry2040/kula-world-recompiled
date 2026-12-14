# Build environment for the Kula World decomp:
# MIPS binutils, old PSX GCC builds (decompals/old-gcc), maspsx (PsyQ ASPSX emulation)
FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends \
        binutils-mips-linux-gnu cpp make python3 curl ca-certificates git \
    && rm -rf /var/lib/apt/lists/*
ARG OLDGCC=https://github.com/decompals/old-gcc/releases/download/0.17
RUN for v in 2.7.2-psx 2.8.0-psx 2.8.1-psx 2.91.66-psx 2.95.2-psx; do \
        mkdir -p /opt/gcc-$v && curl -sSL $OLDGCC/gcc-$v.tar.gz | tar xz -C /opt/gcc-$v; \
    done
# pinned maspsx commit
RUN git clone https://github.com/mkst/maspsx /opt/maspsx \
    && git -C /opt/maspsx checkout 2ef6e9cdd32a08d63955bd1982cb07d2c9e912fc
WORKDIR /work
