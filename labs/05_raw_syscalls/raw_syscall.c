#include "raw_syscall.h"

/*
 * TODO:
 * Replace each stub with inline assembly using the Linux x86-64 syscall ABI.
 *
 * Register map:
 *   rax = syscall number
 *   rdi = arg0
 *   rsi = arg1
 *   rdx = arg2
 *
 * syscall clobbers rcx and r11. Include "memory" in the clobber list.
 *
 * Return the raw value from rax without converting errors to errno.
 */

long raw_syscall0(long nr) {
    (void)nr;
    return -38; /* -ENOSYS: intentionally incomplete starter */
}

long raw_syscall1(long nr, long arg0) {
    (void)nr;
    (void)arg0;
    return -38;
}

long raw_syscall2(long nr, long arg0, long arg1) {
    (void)nr;
    (void)arg0;
    (void)arg1;
    return -38;
}

long raw_syscall3(long nr, long arg0, long arg1, long arg2) {
    (void)nr;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    return -38;
}

