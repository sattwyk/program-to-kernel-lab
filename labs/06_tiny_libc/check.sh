#!/usr/bin/env sh
set -eu

status=0
output=$(./build/demo 2>&1 || true)
printf '%s\n' "$output"

if printf '%s\n' "$output" | grep -q "Lab 06 tiny_write reached stdout"; then
  echo "tiny_write produced output"
else
  echo "TODO incomplete: tiny_write should write through the syscall ABI" >&2
  status=1
fi

if printf '%s\n' "$output" | grep -Eq "tiny_openat returned [0-9]+"; then
  echo "tiny_openat opened the sandbox file"
else
  echo "TODO incomplete: tiny_openat should open ../sandbox/lab06_input.txt" >&2
  status=1
fi

errno_output=$(./build/errno_probe 2>&1 || true)
printf '%s\n' "$errno_output"

if printf '%s\n' "$errno_output" | grep -Eq "errno_probe rc=-1 tiny_errno=[1-9][0-9]*"; then
  echo "tiny errno conversion works"
else
  echo "TODO incomplete: wrappers should convert raw negative errors to -1 and tiny_errno" >&2
  status=1
fi

if command -v timeout >/dev/null; then
  set +e
  timeout 2s ./build/exit_probe
  exit_status=$?
  set -e

  if [ "$exit_status" -eq 23 ]; then
    echo "tiny_exit terminates with the requested status"
  else
    echo "TODO incomplete: tiny_exit should terminate with status 23, got $exit_status" >&2
    status=1
  fi
else
  echo "warning: skipping tiny_exit assertion because timeout is missing" >&2
fi

exit "$status"
