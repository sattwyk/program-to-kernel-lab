#!/usr/bin/env sh
set -eu

./build/hello | grep -q "hello from Lab 00"
file ./build/hello | grep -q "ELF"

if ! command -v objdump >/dev/null; then
  echo "missing objdump" >&2
  exit 1
fi

if ! command -v readelf >/dev/null; then
  echo "missing readelf" >&2
  exit 1
fi

if ! command -v strace >/dev/null; then
  echo "warning: strace is missing on this host; Dockerfile installs it" >&2
else
  strace -o ./build/check.strace ./build/hello >/dev/null
  grep -q "write" ./build/check.strace
fi

if ! command -v gdb >/dev/null; then
  echo "warning: gdb is missing on this host; Dockerfile installs it" >&2
fi

echo "Lab 00 check passed"
