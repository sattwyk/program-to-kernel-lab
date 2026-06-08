#include <stdio.h>

#include "raw_syscall.h"

int main(void) {
    long pid = raw_syscall0(LAB_SYS_getpid);
    printf("raw getpid returned %ld\n", pid);
    return pid > 0 ? 0 : 1;
}

