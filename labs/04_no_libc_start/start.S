/*
 * Lab 04 starter.
 *
 * This file intentionally uses the Linux x86-64 syscall ABI directly.
 * There is no C runtime and no libc. The linker entry symbol is _start.
 */

.equ SYS_exit, 60

.section .text
.global _start
.type _start, @function

_start:
    /*
     * TODO:
     *   1. Put the syscall number for exit in %rax.
     *   2. Put the desired exit status in %rdi.
     *   3. Execute syscall.
     *
     * The starter exits, but with the wrong status so make check fails.
     * Change the status to 42 after you inspect the binary.
     */
    mov $SYS_exit, %rax
    mov $0, %rdi
    syscall

    /*
     * If execution reaches here, something went wrong. hlt is privileged
     * in user mode and should trap, so do not rely on this path.
     */
1:
    jmp 1b

