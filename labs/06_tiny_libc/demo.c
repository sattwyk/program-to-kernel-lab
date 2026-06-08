#include <stdio.h>

#include "tiny_libc/tiny_syscall.h"

int main(void) {
    const char *msg = "Lab 06 tiny_write reached stdout\n";
    long wrote = tiny_write(1, msg, tiny_strlen(msg));
    printf("tiny_write returned %ld tiny_errno=%d\n", wrote, tiny_errno);

    long fd = tiny_openat(TINY_AT_FDCWD, "../sandbox/lab06_input.txt", TINY_O_RDONLY, 0);
    printf("tiny_openat returned %ld tiny_errno=%d\n", fd, tiny_errno);

    if (fd >= 0) {
        (void)tiny_raw_syscall1(TINY_SYS_close, fd);
    }

    return wrote > 0 && fd >= 0 ? 0 : 1;
}

