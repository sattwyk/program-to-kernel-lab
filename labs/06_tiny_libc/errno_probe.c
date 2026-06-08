#include <stdio.h>

#include "tiny_libc/tiny_syscall.h"

int main(void) {
    tiny_errno = 0;
    long rc = tiny_write(-1, "x", 1);
    printf("errno_probe rc=%ld tiny_errno=%d\n", rc, tiny_errno);
    return rc == -1 && tiny_errno > 0 ? 0 : 1;
}

