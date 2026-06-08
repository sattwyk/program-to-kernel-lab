#!/usr/bin/env sh
set -eu

status=0

if ./build/demo_getpid | grep -Eq "raw getpid returned [1-9][0-9]*"; then
  echo "raw_syscall0 appears complete"
else
  echo "TODO incomplete: raw_syscall0 should return a real pid for SYS_getpid" >&2
  status=1
fi

if ./build/demo_write | grep -q "Lab 05 raw write says hello"; then
  echo "raw_syscall3 appears able to write"
else
  echo "TODO incomplete: raw_syscall3 should make SYS_write reach stdout" >&2
  status=1
fi

set +e
./build/demo_exit
exit_status=$?
set -e

if [ "$exit_status" -eq 17 ]; then
  echo "raw_syscall1 appears able to exit"
else
  echo "TODO incomplete: raw_syscall1 should make SYS_exit terminate with status 17, got $exit_status" >&2
  status=1
fi

if ./build/demo_open_read_close | grep -q "Lab 05 input inside labs/sandbox"; then
  echo "raw read/open/close path appears complete"
else
  echo "TODO incomplete: openat/read/close raw syscall path is not working yet" >&2
  status=1
fi

exit "$status"
