# Glossary

Keep this file short and edit it as your definitions improve.

- ABI: The binary-level agreement about registers, stack layout, calling conventions, syscall numbers, object formats, and return values.
- API: The source-level interface you call from code, such as `printf` or `write`.
- ELF: The executable and linkable file format used by Linux for objects, shared libraries, and executables.
- libc: A user-space library that implements C runtime startup, standard C functions, and wrappers around many kernel syscalls.
- linker: The tool that resolves symbols and arranges code/data into an executable or shared object.
- loader: Kernel and dynamic-loader code that maps an executable and shared libraries into a process.
- object file: Compiler/assembler output containing machine code, symbols, sections, and relocations.
- relocation: A note saying some address or symbol value must be filled in later.
- syscall: A controlled CPU instruction that transitions from user mode to kernel mode using an ABI-defined register layout.
- trap: A synchronous control transfer caused by an instruction or fault.

