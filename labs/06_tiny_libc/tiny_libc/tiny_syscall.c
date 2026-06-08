#include "tiny_syscall.h"

/*
 * TODO:
 * Implement these just like Lab 05, but keep them private to this tiny libc.
 * Return raw rax values. Do not set tiny_errno here.
 */

long tiny_raw_syscall0(long nr) {
    (void)nr;
    return -38;
}

long tiny_raw_syscall1(long nr, long arg0) {
    (void)nr;
    (void)arg0;
    return -38;
}

long tiny_raw_syscall2(long nr, long arg0, long arg1) {
    (void)nr;
    (void)arg0;
    (void)arg1;
    return -38;
}

long tiny_raw_syscall3(long nr, long arg0, long arg1, long arg2) {
    (void)nr;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    return -38;
}

