#include "tiny_syscall.h"

void tiny_exit(int status) {
    /*
     * TODO:
     * Call TINY_SYS_exit using tiny_raw_syscall1.
     * If the syscall returns, spin forever.
     */
    (void)status;

    for (;;) {
    }
}

