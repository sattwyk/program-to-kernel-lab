#!/usr/bin/env sh
set -eu

if [ "$#" -ne 1 ]; then
  echo "usage: $0 path/to/elf-or-object" >&2
  exit 2
fi

target=$1

if [ ! -e "$target" ]; then
  echo "missing file: $target" >&2
  exit 1
fi

echo "== file =="
file "$target"

echo
echo "== readelf -h =="
readelf -h "$target"

echo
echo "== readelf -s first 80 lines =="
readelf -s "$target" | sed -n '1,80p'

echo
echo "== nm first 80 lines =="
nm -a "$target" 2>/dev/null | sed -n '1,80p' || true

echo
echo "== objdump -d first 120 lines =="
objdump -d "$target" 2>/dev/null | sed -n '1,120p' || true

