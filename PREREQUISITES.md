# Prerequisites

This file is the background map for the lab. It is deliberately not a solution guide: it explains the tools, vocabulary, and machine-level agreements you need before attempting the TODOs, but it does not provide completed lab code.

Use it in two passes:

1. Skim the whole file before Lab 00.
2. Revisit the relevant section when a lab asks you to inspect something unfamiliar.

## Minimum Readiness Checklist

You are ready to start if you can do these without panic, even if you still need to look up details:

- Run `make`, `gcc`, `objdump`, `readelf`, `nm`, `strace`, and `gdb`.
- Read small C programs with pointers, arrays, string literals, and function calls.
- Recognize hexadecimal numbers like `0x400000`.
- Understand that a pointer is an address.
- Understand that an object file can reference symbols not yet defined.
- Know that Linux user programs normally call libc, and libc may call the kernel.
- Know that x86-64 has named registers such as `rax`, `rdi`, and `rsp`.
- Know that a syscall uses a different ABI than a normal C function call.
- Know that user mode and kernel mode are different CPU privilege levels.

You do not need to be fluent in all of this before starting. The labs are where the fluency comes from.

## Safety Baseline

Stay inside this repo.

- Do not run syscall experiments against raw block devices such as `/dev/sda`, `/dev/nvme0n1`, or loop devices.
- Do not use `sudo` for these labs unless you are installing packages outside the repo.
- Do not load kernel modules.
- Do not write to `/boot`, `/lib/modules`, or system configuration paths.
- Keep file demos inside `labs/sandbox/`.
- Use QEMU only through the lab Makefile.

When a lab mentions `open`, `read`, `write`, or `close`, the intended target is an ordinary file in the sandbox or standard output.

## Shell and Make Basics

You will run most experiments from a shell.

Useful commands:

```sh
pwd                 # print current directory
ls                  # list files
cd labs/00_toolchain
make build
make run
make check
make clean
```

Make reads a file named `Makefile`. A target is a named action:

```make
build: program

program: main.c
	gcc main.c -o program
```

Important detail: recipe lines in Makefiles start with a tab, not spaces.

## C Knowledge You Need

### Translation Units

A `.c` file is a translation unit. The compiler processes each translation unit mostly independently.

That means this is legal in one file:

```c
extern int my_add(int left, int right);
```

The compiler can emit a reference to `my_add` before the linker has seen the implementation.

### Declarations and Definitions

A declaration says something exists:

```c
int my_add(int left, int right);
```

A definition provides storage or code:

```c
int my_add(int left, int right) {
    return left + right;
}
```

Lab 02 depends on this distinction.

### Pointers

A pointer is a value that holds an address. If `buf` is an array of bytes, then passing `buf` to a function usually passes the address of its first byte.

You will see pointer values become integer-sized syscall arguments. For example, a buffer pointer can be placed in a register so the kernel knows where user-space bytes live.

### Strings

A C string is a sequence of nonzero bytes followed by a zero byte:

```c
"hello"
```

This occupies six bytes: `h`, `e`, `l`, `l`, `o`, and `\0`.

Syscalls such as `write` do not automatically know string lengths. A byte count must be supplied separately.

### Integer Widths

On Linux x86-64, the common LP64 model means:

```text
char      1 byte
short     2 bytes
int       4 bytes
long      8 bytes
pointer   8 bytes
```

Do not assume this is universal across all platforms; it is the relevant model for these labs.

### Return Values and Error Conventions

C functions define their own API-level return conventions. For example, libc `write` returns `-1` on error and sets `errno`.

Raw Linux syscalls use a lower-level convention: successful return values and raw negative error numbers are returned in a register. Libc adapts this into the nicer C API convention.

That difference matters in Labs 05 and 06.

## Number Formats

You will see decimal, hexadecimal, and sometimes binary.

```text
42         decimal
0x2a       hexadecimal
0b101010   binary, accepted by some tools/languages
```

Hex is common because addresses, register contents, flags, and machine code bytes line up naturally with powers of two.

One byte is eight bits. Two hex digits represent one byte:

```text
0xff = 11111111b = 255 decimal
```

## Endianness

x86-64 is little-endian. Multi-byte integers are stored with the least significant byte first.

If the 32-bit value `0x12345678` is stored in memory, the bytes appear as:

```text
78 56 34 12
```

This matters when inspecting raw bytes with `objdump`, `xxd`, or GDB.

## Compiler Pipeline

The C toolchain has stages. Labs 00-03 make these stages visible.

```text
source.c
  -> preprocessor
  -> compiler
  -> assembler
  -> object file
  -> linker
  -> executable
```

Useful commands:

```sh
gcc -E main.c -o main.i       # preprocess only
gcc -S main.c -o main.s       # compile to assembly
gcc -c main.c -o main.o       # compile and assemble to object file
gcc main.o -o program         # link
```

`gcc` is often a driver. It invokes other tools behind the scenes, including the assembler and linker.

## Optimization Levels

The compiler is allowed to transform code if the transformed code has the same observable behavior under the C rules.

Common levels:

```text
-O0   easier to inspect, little optimization
-O2   optimized code, often less source-shaped
-g    include debug information
```

In optimized output:

- Simple functions may be inlined.
- Constant calculations may disappear.
- Calls may be reordered around buffering or optimization rules.
- Assembly may no longer look like the source line-by-line.

Lab 01 asks you to compare this.

## Assembly Basics

The labs use Linux x86-64 and mostly GNU assembler syntax.

### AT&T Syntax

GNU tools often print AT&T syntax:

```asm
mov $60, %rax
mov $0, %rdi
syscall
```

AT&T syntax reminders:

- Registers usually start with `%`.
- Immediates usually start with `$`.
- Source operand comes before destination operand.
- `mov $1, %rax` means "put immediate value 1 into `rax`".

Intel syntax reverses the operand order and omits `%` and `$`. If you read online examples, check which syntax they use.

### Registers You Will See

General-purpose x86-64 registers:

```text
rax  rbx  rcx  rdx
rsi  rdi
rbp  rsp
r8   r9   r10  r11  r12  r13  r14  r15
rip  instruction pointer
rflags status/control flags
```

Partial register names exist:

```text
rax  64-bit
eax  lower 32 bits
ax   lower 16 bits
al   lower 8 bits
```

`rsp` is the stack pointer. `rip` is the address of the next instruction.

### Common Instructions

You do not need to memorize the full instruction set. These are enough to start:

```text
mov     copy data
lea     compute address-like expression
add     add
sub     subtract
cmp     compare by subtracting for flags
jmp     unconditional jump
je/jz   jump if equal / zero
jne     jump if not equal
call    call function
ret     return from function
push    decrement stack pointer and store
pop     load and increment stack pointer
syscall enter kernel through syscall mechanism
int3    breakpoint trap
hlt     halt CPU; privileged in normal user-space use
```

## C Function ABI vs Syscall ABI

This is one of the most important distinctions in the repo.

### System V AMD64 C Function Calling Convention

For ordinary C function calls on Linux x86-64, the first integer or pointer arguments are passed in:

```text
arg1  rdi
arg2  rsi
arg3  rdx
arg4  rcx
arg5  r8
arg6  r9
return value  rax
```

The stack is also part of the ABI. It holds return addresses, spilled values, and arguments that do not fit in registers.

### Linux x86-64 Syscall ABI

For the `syscall` instruction on Linux x86-64:

```text
syscall number  rax
arg1            rdi
arg2            rsi
arg3            rdx
arg4            r10
arg5            r8
arg6            r9
return value    rax
clobbered       rcx, r11
```

Notice the difference: C function argument 4 uses `rcx`, but syscall argument 4 uses `r10`.

The kernel does not receive a C function call. It receives machine state.

## Stack Basics

The stack is memory used for function calls, local storage, saved registers, and return addresses.

On x86-64 Linux user-space, the stack grows downward: pushing data usually decreases `rsp`.

Conceptually:

```text
high addresses
  environment
  argv
  argc
  stack frames
low addresses
```

The exact initial stack layout is part of the process ABI. Lab 04 and Challenge 2 touch this.

## Object Files and ELF

Linux uses ELF: Executable and Linkable Format.

ELF files can be:

- Relocatable object files, usually `.o`.
- Executables.
- Shared libraries, usually `.so`.
- Core dumps.

Useful commands:

```sh
file program
readelf -h program
readelf -S program
readelf -s program
readelf -r main.o
objdump -d program
objdump -dr main.o
nm main.o
nm -D program
```

Common ELF concepts:

```text
ELF header      identifies file type, machine type, entry point
section         compiler/linker organization unit
segment         loader mapping unit
symbol          named code or data location
relocation      place that must be fixed up later
entry point     address where execution begins
```

Common sections:

```text
.text       machine code
.rodata     read-only data, often string literals
.data       initialized writable data
.bss        zero-initialized writable data
.symtab     symbol table
.strtab     string table
.rela.*     relocation entries
.dynamic    dynamic linking metadata
```

Lab 02 focuses on symbols and relocations. Lab 03 focuses on dynamic linking.

## Symbols

Symbols give names to code or data.

`nm` output examples:

```text
T my_function   symbol defined in text/code
D global_data   initialized data
B zero_data     bss data
U printf        undefined here; must be resolved later
```

An undefined symbol is not automatically a bug. It is often the point of linking.

## Linking

The linker combines object files and libraries into a final artifact.

It resolves symbol references, applies relocations, arranges sections, and chooses an entry point.

Two broad styles:

```text
static linking    code copied into the executable
dynamic linking   executable records shared-library dependencies
```

Most normal Linux C programs are dynamically linked against libc.

## Dynamic Loader, PLT, and GOT

For dynamically linked programs, the kernel maps the executable and arranges for the dynamic loader to run. The dynamic loader maps shared libraries such as libc and resolves needed symbols.

Terms you may see:

```text
ld-linux      dynamic loader program
PLT           procedure linkage table, call stubs for dynamic functions
GOT           global offset table, addresses used by dynamic linking
NEEDED        shared library dependency in ELF dynamic metadata
```

You do not need to fully master PLT/GOT for this lab. You need to recognize that a call to `printf` in source may become a call through dynamic-linking machinery before libc actually runs.

## libc

libc is user-space code. It is not the kernel.

It commonly provides:

- C runtime startup before `main`.
- Standard functions such as `printf`, `malloc`, `free`, `open`, `read`, and `write`.
- Wrappers around syscalls.
- Thread-local `errno`.
- Buffered I/O through `FILE *`.
- Process startup and shutdown helpers.

Important distinction:

```text
printf   libc API
write    libc API and also a syscall name/number on Linux
syscall  CPU/kernel transition mechanism
```

Source-level function names do not map one-to-one to syscalls. For example, `printf` may buffer data and eventually call `write`, and `open` may be implemented using `openat`.

## `main` Is Not the First Instruction

Normal C programs do not start at `main`.

The rough flow is:

```text
kernel loader
  -> ELF entry point
  -> C runtime startup code
  -> main(argc, argv, envp)
  -> exit handling
  -> kernel exit syscall
```

Lab 04 removes libc startup so you can work with `_start` directly.

## File Descriptors

Linux processes refer to open files through small integers called file descriptors.

Standard descriptors:

```text
0  stdin
1  stdout
2  stderr
```

`write(1, buf, n)` writes `n` bytes from `buf` to standard output.

The kernel tracks what each file descriptor means for each process.

## Syscalls

A syscall is a controlled way for user-space code to ask the kernel to do something.

The kernel is the authority for operations such as:

- Reading and writing files.
- Creating processes.
- Mapping memory.
- Opening paths.
- Exiting a process.

The labs use safe syscalls:

```text
read
write
close
getpid
exit
openat
```

The syscall number goes in `rax`; arguments go in ABI-defined registers; the `syscall` instruction transfers control to the kernel.

## `errno`

`errno` is not a CPU trap and not a kernel exception object.

The kernel returns raw negative error numbers for syscall failures. Libc wrappers usually convert:

```text
raw kernel return: -2
libc API return:   -1
errno:             2
```

Lab 06 builds a tiny version of this adapter behavior.

## Process Memory Layout

A running process has a virtual address space. Common regions:

```text
text/code
read-only data
writable data
heap
shared libraries
stack
kernel-reserved high addresses
```

Virtual memory means a pointer value is meaningful in the context of a particular process. The same numeric address in another process can mean something else.

## `strace`

`strace` observes syscalls made by a process.

Examples:

```sh
strace ./program
strace -e trace=read,write,openat,close ./program
strace -o trace.txt ./program
```

Use `strace` to compare what source code appears to do with what kernel requests actually happen.

Common observation: a program that only calls `printf` in source may show `write` syscalls.

## `gdb`

GDB lets you inspect a running program.

Useful commands:

```text
starti              start at the first instruction
break main          break at main
break _start        break at _start
info registers      show register state
x/16i $rip          show instructions at current RIP
si                  step one instruction
ni                  next instruction
disassemble         disassemble current function
quit
```

For these labs, GDB is most useful when you want to see the instruction pointer, stack pointer, and syscall registers immediately before an instruction.

## CPU Privilege and Traps

x86 CPUs support privilege levels. Operating systems use this to separate user programs from kernel code.

Simplified model:

```text
user mode    ordinary application code
kernel mode  privileged OS code
```

User programs cannot directly perform privileged operations. They must enter the kernel through controlled mechanisms such as:

```text
syscall instruction
interrupt/trap gates
faults and exceptions
timer interrupts
```

The CPU provides the mechanism for switching mode and control flow. The kernel decides what to do after it receives control.

Labs 07 and 08 simulate this idea. Lab 09 boots a tiny kernel in QEMU to make it more concrete.

## QEMU and the Toy Kernel

QEMU is an emulator/virtualizer. In this repo it is used to run a toy kernel without touching the host kernel or bootloader.

You need only these ideas for Lab 09:

- A kernel is code loaded into a privileged execution environment.
- Early kernel code cannot assume libc exists.
- Freestanding C avoids normal hosted C runtime assumptions.
- VGA text memory and serial ports are simple output devices.
- An interrupt descriptor table tells the CPU where certain handlers live.
- `int3` is a breakpoint trap instruction.

This is intentionally not a full OS path.

## Common Gotchas

### Buffered Output Reorders What You See

`printf` output may be buffered, while `write` goes directly to a file descriptor. This can make `write` output appear before earlier `printf` calls.

### `open` May Show Up as `openat`

Modern libc implementations may implement `open` using the `openat` syscall. Trust `strace` for what reached the kernel.

### Compiler Output Is Not Source-Shaped

Optimization can inline, remove, or rewrite code. Use `-O0` when learning the shape, then compare with `-O2`.

### `gcc` Is Not Just the Compiler

`gcc` often drives preprocessing, compiling, assembling, and linking. Use `-E`, `-S`, and `-c` to stop at specific stages.

### Undefined Symbols Can Be Normal

An object file with `U printf` or `U my_add` can be correct. The linker may resolve it later.

### Syscall ABI Is Not the Same as C ABI

The fourth argument is the easiest place to get confused: C calls use `rcx`; Linux x86-64 syscalls use `r10`.

## What Not To Memorize

Do not memorize every ELF section, every x86 instruction, or every syscall number. Learn how to inspect and verify.

Good habits:

- Ask "which tool can show this?"
- Run the exact command.
- Compare source, assembly, object file, executable, and trace.
- Write one concrete observation in `notes/questions.md`.

## References

Use these when the file gets too short for what you need.

- Linux man-pages: [`syscall(2)`](https://man7.org/linux/man-pages/man2/syscall.2.html), [`syscalls(2)`](https://man7.org/linux/man-pages/man2/syscalls.2.html), [`elf(5)`](https://man7.org/linux/man-pages/man5/elf.5.html), [`strace(1)`](https://man7.org/linux/man-pages/man1/strace.1.html)
- System V AMD64 ABI: [x86-64 psABI reference PDF](https://refspecs.linuxfoundation.org/elf/x86_64-abi-0.99.pdf)
- GNU Binutils manual: [`objdump`, `readelf`, `nm`, and related tools](https://sourceware.org/binutils/docs/binutils/)
- GCC manual: [Invoking GCC](https://gcc.gnu.org/onlinedocs/gcc/Invoking-GCC.html), [Overall Options](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html)
- GDB manual: [Debugging with GDB](https://sourceware.org/gdb/current/onlinedocs/gdb.html/)
- Intel architecture manuals: [Intel 64 and IA-32 Architectures Software Developer Manuals](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)
- OSDev Wiki: [Bare Bones](https://wiki.osdev.org/Bare_Bones), [Interrupt Descriptor Table](https://wiki.osdev.org/Interrupt_Descriptor_Table), [Serial Ports](https://wiki.osdev.org/Serial_Ports)

