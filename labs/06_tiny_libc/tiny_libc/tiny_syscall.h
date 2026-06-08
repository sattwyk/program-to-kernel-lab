#ifndef TINY_SYSCALL_H
#define TINY_SYSCALL_H

#define TINY_SYS_read    0
#define TINY_SYS_write   1
#define TINY_SYS_close   3
#define TINY_SYS_getpid  39
#define TINY_SYS_exit    60
#define TINY_SYS_openat  257

#define TINY_AT_FDCWD   (-100L)
#define TINY_O_RDONLY   0

extern int tiny_errno;

long tiny_raw_syscall0(long nr);
long tiny_raw_syscall1(long nr, long arg0);
long tiny_raw_syscall2(long nr, long arg0, long arg1);
long tiny_raw_syscall3(long nr, long arg0, long arg1, long arg2);

long tiny_write(int fd, const void *buf, unsigned long count);
long tiny_openat(int dirfd, const char *path, int flags, unsigned long mode);
void tiny_exit(int status) __attribute__((noreturn));
unsigned long tiny_strlen(const char *text);

#endif

