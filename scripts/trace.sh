#!/usr/bin/env sh
set -eu

if [ "$#" -lt 1 ]; then
  echo "usage: $0 program [args...]" >&2
  exit 2
fi

echo "== strace =="
strace -f -e trace=%process,%file,%memory,%desc "$@"

