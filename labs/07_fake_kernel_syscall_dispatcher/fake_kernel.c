#include <stdint.h>
#include <stdio.h>

#include "abi.h"

void fake_syscall_dispatch(struct cpu_state *cpu) {
    /*
     * TODO:
     * The fake kernel interprets cpu->rax as a syscall number.
     * It must place the return value back into cpu->rax.
     */
    switch (cpu->rax) {
    case SYS_FAKE_GETPID:
        /* TODO: return a fake pid such as 4242 in cpu->rax. */
        cpu->rax = (uint64_t)-38;
        break;

    case SYS_FAKE_WRITE:
        /*
         * TODO:
         *   rdi = fd
         *   rsi = user pointer
         *   rdx = byte count
         *
         * For fd 1 or 2, print those bytes with fwrite.
         * Return the byte count in rax.
         */
        cpu->rax = (uint64_t)-38;
        break;

    case SYS_FAKE_EXIT:
        /*
         * TODO:
         * Treat rdi as the exit status.
         * Set FAKE_EXITED_FLAG in cpu->flags and return 0 in rax.
         */
        cpu->rax = (uint64_t)-38;
        break;

    default:
        cpu->rax = (uint64_t)-38;
        break;
    }
}

