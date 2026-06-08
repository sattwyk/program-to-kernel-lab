# Lab 04: No libc, Custom `_start`

Goal: write a tiny program without `main` and without libc startup code.

You will edit `start.S`.

## Commands

```sh
make build
make readelf
make objdump
make run
make check
```

## Tasks

- Inspect the ELF entry point with `readelf -h build/no_libc`.
- Find the `_start` symbol with `nm build/no_libc`.
- Change the starter `_start` so it exits with status `42`.
- Use the Linux x86-64 raw syscall ABI directly.

## Do Not Skip This Inspection

```sh
readelf -h build/no_libc
objdump -d build/no_libc
gdb ./build/no_libc
```

In GDB, try:

```text
starti
info registers
x/8i $rip
si
```

## Expected Observations

- There is no `main`.
- The ELF entry point points at `_start`.
- libc normally provides startup code before your `main` runs.
- The OS loader jumps to an entry point; it does not call C `main` directly.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- Which instruction was first?
- Which register held syscall number `60`?
- Which register held the exit status?

Solution note: after trying this yourself, compare with `../../solutions/lab04_start.S.solution`.

