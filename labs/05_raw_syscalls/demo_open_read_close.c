#include "raw_syscall.h"

static long cstr_len(const char *text) {
    long n = 0;
    while (text[n] != '\0') {
        n++;
    }
    return n;
}

static void raw_puts(const char *text) {
    (void)raw_syscall3(LAB_SYS_write, 1, (long)text, cstr_len(text));
}

int main(void) {
    char buf[128];
    const char *path = "../sandbox/lab05_input.txt";

    /*
     * openat really takes four syscall arguments. This read-only case does
     * not use mode, so the demo waits until Challenge 1 for raw_syscall4.
     */
    long fd = raw_syscall3(LAB_SYS_openat, LAB_AT_FDCWD, (long)path, LAB_O_RDONLY);
    if (fd < 0) {
        raw_puts("openat failed; implement raw_syscall3 first\n");
        return 1;
    }

    long nread = raw_syscall3(LAB_SYS_read, fd, (long)buf, sizeof(buf));
    if (nread < 0) {
        raw_puts("read failed\n");
        (void)raw_syscall1(LAB_SYS_close, fd);
        return 1;
    }

    (void)raw_syscall3(LAB_SYS_write, 1, (long)buf, nread);
    (void)raw_syscall1(LAB_SYS_close, fd);
    return 0;
}

