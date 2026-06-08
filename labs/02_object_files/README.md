# Lab 02: Object Files and Symbols

Goal: understand unresolved symbols and what the linker resolves.

## Commands

```sh
make build
make run
make symbols
make relocs
make broken-link
```

`make broken-link` is expected to fail because it tries to link `main.o` without `my_add.o`.

## Tasks

- Compile `main.c` into `build/main.o`.
- Use `nm build/main.o` and find `U my_add`.
- Run `make broken-link` and read the linker error.
- Link both object files and inspect the final executable.

## Expected Observations

- The compiler can emit a reference to `my_add` without seeing its implementation.
- The object file records a symbol reference and relocation.
- The linker resolves that reference once `my_add.o` is included.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- What did `U my_add` mean?
- Which command showed relocations?
- What changed in the final executable?

