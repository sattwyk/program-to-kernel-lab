#include "tiny_syscall.h"

unsigned long tiny_strlen(const char *text) {
    unsigned long n = 0;
    while (text[n] != '\0') {
        n++;
    }
    return n;
}

