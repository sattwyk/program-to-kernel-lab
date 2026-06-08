#ifndef RAW_SYSCALL_H
#define RAW_SYSCALL_H

/*
 * Linux x86-64 syscall numbers used in this lab.
 * Keeping them local makes the ABI visible.
 */
#define LAB_SYS_read    0
#define LAB_SYS_write   1
#define LAB_SYS_close   3
#define LAB_SYS_getpid  39
#define LAB_SYS_exit    60
#define LAB_SYS_openat  257

#define LAB_AT_FDCWD   (-100L)
#define LAB_O_RDONLY   0

long raw_syscall0(long nr);
long raw_syscall1(long nr, long arg0);
long raw_syscall2(long nr, long arg0, long arg1);
long raw_syscall3(long nr, long arg0, long arg1, long arg2);

#endif

