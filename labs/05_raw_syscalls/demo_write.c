#include "raw_syscall.h"

static long cstr_len(const char *text) {
    long n = 0;
    while (text[n] != '\0') {
        n++;
    }
    return n;
}

int main(void) {
    const char *msg = "Lab 05 raw write says hello\n";
    long rc = raw_syscall3(LAB_SYS_write, 1, (long)msg, cstr_len(msg));
    return rc < 0 ? 1 : 0;
}

