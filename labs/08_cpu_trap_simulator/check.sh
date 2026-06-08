#!/usr/bin/env sh
set -eu

output=$(./build/cpu_sim)
printf '%s\n' "$output"

status=0

if printf '%s\n' "$output" | grep -q "after syscall: mode=kernel"; then
  echo "syscall transition works"
else
  echo "TODO incomplete: syscall should switch to kernel mode" >&2
  status=1
fi

if printf '%s\n' "$output" | grep -q "after return: mode=user" &&
   printf '%s\n' "$output" | grep -q "after return: .*trap=none"; then
  echo "return-to-user works"
else
  echo "TODO incomplete: cpu_return_to_user should restore user mode and clear the trap" >&2
  status=1
fi

if printf '%s\n' "$output" | grep -q "after privileged instruction: mode=kernel"; then
  echo "privileged-in-user trap works"
else
  echo "TODO incomplete: privileged user instruction should trap to kernel mode" >&2
  status=1
fi

if printf '%s\n' "$output" | grep -q "after timer: mode=kernel"; then
  echo "timer interrupt works"
else
  echo "TODO incomplete: timer tick should enter kernel mode" >&2
  status=1
fi

exit "$status"
