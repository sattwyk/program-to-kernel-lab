# Lab 00: Toolchain Sanity

Goal: verify that the compiler, assembler, linker, `objdump`, `readelf`, `strace`, and `gdb` are available.

## Commands

```sh
make
make run
make asm
make objdump
make readelf
make strace
```

## Do Not Skip This Inspection

```sh
objdump -d build/hello | sed -n '1,120p'
readelf -h build/hello
strace ./build/hello
```

## Expected Observations

- `hello.c` becomes an ELF executable.
- Your source calls `printf`.
- `strace` shows syscalls such as `write`, `mmap`, `brk`, `openat`, or `exit_group`.
- The source-level C function list and syscall list are not the same list.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- What source-level function did you call?
- Which syscall actually wrote bytes to the terminal?
- Which tool showed the executable entry point?

