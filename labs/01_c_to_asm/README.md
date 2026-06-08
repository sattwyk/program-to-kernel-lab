# Lab 01: C Source to Assembly

Goal: show that the compiler emits normal machine instructions and function calls. It does not emit "OS calls" for `printf`.

## Commands

```sh
make build
make asm
make objdump
make run
```

The Makefile intentionally shows the raw compiler commands:

```sh
gcc -O0 -S main.c -o build/main_O0.s
gcc -O2 -S main.c -o build/main_O2.s
gcc -O0 -g main.c -o build/c_to_asm
objdump -d build/c_to_asm
```

## Tasks

- Find `call` instructions in `build/main_O0.s`.
- Identify calls that target libc functions.
- Compare `build/main_O0.s` with `build/main_O2.s`.
- Find any call that remains unresolved until linking.

## Expected Observations

- The compiler emits calls to functions by name or through relocation records.
- `-O2` may inline, fold constants, or change control flow.
- The compiler knows C syntax and target machine rules; it does not know the final addresses of external libc functions.
- The direct `write` output may appear before buffered `printf` output.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- What did the compiler know?
- What did it leave for the assembler or linker?
- Which source-level call eventually caused a syscall only after libc ran?
