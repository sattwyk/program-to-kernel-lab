FROM debian:bookworm

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       build-essential \
       ca-certificates \
       clang \
       file \
       gdb \
       less \
       make \
       man-db \
       nasm \
       qemu-system-x86 \
       strace \
       xxd \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspaces/os-abi-cpu-lab

CMD ["/bin/bash"]

