# Lab 05: Raw Syscalls

Goal: implement direct Linux x86-64 syscall wrappers in C with inline assembly.

You will edit `raw_syscall.c`.

## Commands

```sh
make build
make run
make strace
make check
```

## Tasks

- Implement `raw_syscall0`, `raw_syscall1`, `raw_syscall2`, and `raw_syscall3`.
- Use syscall numbers for `write`, `exit`, `getpid`, `openat`, `read`, and `close`.
- Compare raw syscall demos with libc calls using `strace`.
- Keep file demos inside `../sandbox/`.

## Linux x86-64 Syscall ABI Questions

Answer in `../../notes/questions.md`.

- Which register holds the syscall number?
- Which registers hold arguments 1, 2, and 3?
- Which registers are clobbered by `syscall`?
- Where is the return value placed?
- How are errors represented before libc converts them to `errno`?

## Expected Observations

- A raw syscall returns a negative value like `-2` or `-38` for errors.
- libc normally turns that into `-1` and sets `errno`.
- `openat` has four arguments; this lab opens read-only files with a simplified three-argument path. Challenge 1 asks you to implement `raw_syscall4` correctly.

Solution note: after trying this yourself, compare with `../../solutions/lab05_raw_syscall.c.solution`.

