#!/usr/bin/env sh
set -eu

nm ./build/main.o | grep -q " U my_add"
./build/symbols | grep -q "my_add(20, 22) = 42"

if gcc ./build/main.o -o ./build/check_broken 2>./build/check_broken.err; then
  echo "linking main.o alone unexpectedly succeeded" >&2
  exit 1
fi

grep -q "my_add" ./build/check_broken.err
echo "Lab 02 check passed"

