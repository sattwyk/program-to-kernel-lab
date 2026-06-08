#!/usr/bin/env sh
set -eu

set +e
./build/no_libc
status=$?
set -e

if [ "$status" -ne 42 ]; then
  echo "TODO incomplete: build/no_libc should exit with status 42, got $status" >&2
  echo "Hint: inspect start.S and the x86-64 syscall ABI register layout." >&2
  exit 1
fi

readelf -s ./build/no_libc | grep -q " _start"
echo "Lab 04 check passed"

