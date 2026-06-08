.set MULTIBOOT_MAGIC, 0x1BADB002
.set MULTIBOOT_FLAGS, 0x00000003
.set MULTIBOOT_CHECKSUM, -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

.section .multiboot
.align 4
.long MULTIBOOT_MAGIC
.long MULTIBOOT_FLAGS
.long MULTIBOOT_CHECKSUM

.section .text
.code32
.global _start
.type _start, @function
.extern kernel_main

_start:
    cli
    mov $stack_top, %esp

    /* Multiboot passes magic in eax and info pointer in ebx. */
    push %ebx
    push %eax
    call kernel_main

1:
    hlt
    jmp 1b

.global isr3_stub
.type isr3_stub, @function
.extern breakpoint_handler

isr3_stub:
    pusha
    call breakpoint_handler
    popa
    iret

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

