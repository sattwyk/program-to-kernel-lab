# Lab 09: Minimal QEMU Kernel

Goal: boot a tiny toy kernel in QEMU and see a small-scale version of the hardware/kernel boundary.

This lab uses an x86 Multiboot starter because it keeps the boot path inspectable. The earlier syscall labs stay focused on Linux x86-64. A full long-mode transition is intentionally left out of the main path; it is a good extension after you understand this scaffold.

## Commands

```sh
make build
make inspect
make run-qemu
make debug-qemu
```

`make run-qemu` requires `qemu-system-i386` or a compatible QEMU x86 binary. Use the Docker image if your host does not have QEMU.

## What This Kernel Does

- Boots through a Multiboot-compatible entry point.
- Sets up a stack.
- Prints to VGA memory and serial port.
- Installs a minimal IDT entry for breakpoint trap `int3`.
- Triggers `int3`.
- Exits QEMU through the debug-exit device.

## Do Not Skip This Inspection

```sh
readelf -h build/kernel.elf
readelf -S build/kernel.elf
nm build/kernel.elf
objdump -d build/kernel.elf | sed -n '1,220p'
```

## Expected Observations

- A kernel is just code loaded into a privileged execution environment.
- Early kernel code must set up basics that user programs normally inherit.
- The CPU uses tables and entry points to deliver traps.
- OS abstractions are built on top of CPU mechanisms.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- What did QEMU load?
- Which symbol was the entry point?
- What did `int3` prove about trap dispatch?

