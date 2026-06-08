# Questions

Write your answers here as you complete each lab.

## Lab 00

- What source-level calls did you write?
- What syscalls did `strace` show?
- Why are those not the same list?

## Lab 01

- Which calls are still visible in `-O0` assembly?
- Which calls changed or disappeared in `-O2`?
- What did the compiler leave unresolved?

## Lab 02

- Where did `U my_add` appear?
- What changed after linking with `my_add.o`?

## Lab 03

- Which imported symbols came from libc?
- Which syscalls did those libc calls produce?
- Why did `open` become `openat` on your system?

## Lab 04

- What is the ELF entry point?
- Why is `main` absent?
- Which register held the syscall number?

## Lab 05

- Which registers hold syscall arguments 1 through 6?
- Where does the raw return value appear?
- How did a raw error differ from libc `errno`?

## Lab 06

- Which part of your tiny wrapper translated kernel ABI into a C-like API?
- Why is `errno` user-space state?

## Lab 07

- What did the fake kernel receive from the fake user program?
- Why is a syscall number just data?

## Lab 08

- What caused mode transitions in the simulator?
- Which checks were CPU mechanism and which were kernel policy?

## Lab 09

- What did QEMU boot?
- Where did the kernel print?
- What did the breakpoint handler prove?

