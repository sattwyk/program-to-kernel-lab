#!/usr/bin/env sh
set -eu

./build/use_libc | grep -q "labs/sandbox"
nm -D ./build/use_libc | grep -Eq " printf| printf@| U printf"

if command -v strace >/dev/null; then
  strace -o ./build/check.strace -e trace=open,openat,read,write,close,brk,mmap,munmap ./build/use_libc >/dev/null
  grep -Eq "openat|open" ./build/check.strace
  grep -q "write" ./build/check.strace
else
  echo "warning: skipping strace assertion because strace is missing; Dockerfile installs it" >&2
fi

echo "Lab 03 check passed"
