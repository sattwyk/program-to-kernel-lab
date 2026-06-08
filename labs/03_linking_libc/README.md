# Lab 03: Linking with libc

Goal: understand where functions such as `printf`, `malloc`, `write`, and `open` come from, then compare those source-level calls with observed syscalls.

## Commands

```sh
make build
make run
make ldd
make dynamic
make imports
make strace
```

## Tasks

- Use `ldd build/use_libc` to identify the dynamically linked libc.
- Use `readelf -d build/use_libc` to inspect dynamic linking metadata.
- Use `objdump -T build/use_libc` or `nm -D build/use_libc` to find imported symbols.
- Use `strace ./build/use_libc` to see syscalls.

## Expected Observations

- `printf`, `malloc`, `write`, and `open` are imported from shared libraries.
- `printf` may eventually produce a `write` syscall.
- `open` may appear as `openat` in `strace`.
- `malloc` may or may not call `brk` or `mmap`, depending on allocator behavior and process state.
- `write` output may appear before buffered `printf` output.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- Why does C source not map one-to-one to syscalls?
- What role did libc play?
- Which syscall did `open` become on your machine?
