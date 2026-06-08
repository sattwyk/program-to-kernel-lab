#ifndef FAKE_KERNEL_ABI_H
#define FAKE_KERNEL_ABI_H

#include <stdint.h>

enum {
    SYS_FAKE_WRITE = 1,
    SYS_FAKE_GETPID = 39,
    SYS_FAKE_EXIT = 60
};

#define FAKE_EXITED_FLAG 0x1u

struct cpu_state {
    uint64_t rax;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rdx;
    uint64_t r10;
    uint64_t r8;
    uint64_t r9;
    uint64_t rip;
    uint64_t rsp;
    uint64_t flags;
};

void fake_syscall_dispatch(struct cpu_state *cpu);

#endif

