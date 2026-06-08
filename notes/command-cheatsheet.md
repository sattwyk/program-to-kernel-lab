# Command Cheatsheet

Compile and assemble:

```sh
gcc -E file.c -o file.i
gcc -S file.c -o file.s
gcc -c file.c -o file.o
gcc file.o -o program
```

Inspect object and executable files:

```sh
file program
readelf -h program
readelf -S program
readelf -s program
readelf -r file.o
objdump -d program
objdump -dr file.o
nm file.o
nm -D program
ldd program
```

Trace and debug:

```sh
strace ./program
gdb ./program
```

Useful GDB commands:

```text
starti
break main
break _start
layout asm
x/16i $rip
info registers
si
ni
disassemble
```

