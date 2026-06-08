#!/usr/bin/env sh
set -eu

./build/c_to_asm | grep -q "square(7) = 49"
grep -q "call" ./build/main_O0.s
objdump -dr ./build/main.o | grep -q "R_X86_64"

echo "Lab 01 check passed"

