#!/usr/bin/env sh
set -eu

output=$(./build/fake_syscall 2>&1 || true)
printf '%s\n' "$output"

status=0

if printf '%s\n' "$output" | grep -q "fake getpid returned 4242"; then
  echo "fake GETPID works"
else
  echo "TODO incomplete: SYS_FAKE_GETPID should return 4242" >&2
  status=1
fi

if printf '%s\n' "$output" | grep -q "Lab 07 fake kernel write"; then
  echo "fake WRITE works"
else
  echo "TODO incomplete: SYS_FAKE_WRITE should print bytes from the fake user buffer" >&2
  status=1
fi

if printf '%s\n' "$output" | grep -q "fake exit returned 0"; then
  echo "fake EXIT works"
else
  echo "TODO incomplete: SYS_FAKE_EXIT should return 0 and set a flag" >&2
  status=1
fi

exit "$status"

