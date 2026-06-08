#include "tiny_syscall.h"

static long adapt_raw_return(long raw) {
    /*
     * TODO:
     * Linux syscalls return errors in the range -1 through -4095.
     * Convert that to:
     *   tiny_errno = -raw;
     *   return -1;
     *
     * The starter returns the raw value so make check can point at this TODO.
     */
    return raw;
}

long tiny_write(int fd, const void *buf, unsigned long count) {
    long raw = tiny_raw_syscall3(TINY_SYS_write, fd, (long)buf, (long)count);
    return adapt_raw_return(raw);
}

