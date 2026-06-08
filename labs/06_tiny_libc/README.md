# Lab 06: Tiny libc Wrapper Layer

Goal: build a minimal libc-like adapter layer on top of raw syscalls.

You will edit files under `tiny_libc/`.

## Commands

```sh
make build
make run
make symbols
make check
```

## Tasks

- Implement the tiny raw syscall helpers in `tiny_libc/tiny_syscall.c`.
- Implement `tiny_write`.
- Implement `tiny_exit`.
- Implement `tiny_openat` for the read-only demo path.
- Convert raw negative syscall errors into `-1` and set `tiny_errno`.
- Keep demos inside `../sandbox/`.

## Expected Observations

- libc is an adapter from a convenient C API to the OS ABI.
- The kernel returns raw negative error numbers.
- `errno` is user-space convention and state.
- A wrapper can return `-1` while preserving the real error in `tiny_errno`.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- Which file converted raw syscall errors?
- Why does the kernel not "throw errno"?
- Which parts of this tiny libc are API and which parts are ABI?

Solution note: after trying this yourself, compare with `../../solutions/lab06_tiny_libc.solution`.

