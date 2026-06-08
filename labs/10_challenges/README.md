# Lab 10: Challenges

These are prompts, not solutions. Pick one after labs 00-09 are understandable.

## Challenges

1. Implement `raw_syscall4` and call `openat` correctly, including the `mode` argument in `r10`.
2. Write a no-libc program that prints `argc` and `argv`.
3. Build a tiny wrapper that mimics `perror`.
4. Extend the fake kernel with a file descriptor table.
5. Extend the CPU simulator with page permissions.
6. Add a fake context switch between two processes.
7. Explain why `fork` returns twice using saved `cpu_state`.
8. Compare `strace` output of `printf` versus `write`.
9. Find where the dynamic linker appears in `readelf`.
10. Create a diagram from source to syscall to kernel handler.

## Rules

- Keep file demos inside `../sandbox/`.
- Keep QEMU experiments inside this repo.
- Do not add host-privileged operations.
- Write your reasoning in `../../notes/questions.md`.

