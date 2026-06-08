#include "tiny_syscall.h"

static long adapt_raw_return(long raw) {
    /*
     * TODO:
     * Same conversion as tiny_write:
     *   raw negative kernel error -> -1 and tiny_errno
     */
    return raw;
}

long tiny_openat(int dirfd, const char *path, int flags, unsigned long mode) {
    /*
     * openat has a fourth argument. This read-only starter ignores mode.
     * Challenge 1 asks you to add a correct raw_syscall4 path.
     */
    (void)mode;
    long raw = tiny_raw_syscall3(TINY_SYS_openat, dirfd, (long)path, flags);
    return adapt_raw_return(raw);
}

