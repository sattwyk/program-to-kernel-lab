#!/usr/bin/env sh
set -eu

file ./build/kernel.elf | grep -q "ELF"
readelf -h ./build/kernel.elf | grep -q "Entry point address"
nm ./build/kernel.elf | grep -q " _start"
nm ./build/kernel.elf | grep -q " breakpoint_handler"

echo "Lab 09 build check passed"
echo "Run 'make run-qemu' in this lab to boot the kernel if QEMU is available."

