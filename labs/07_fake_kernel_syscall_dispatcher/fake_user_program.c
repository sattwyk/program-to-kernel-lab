#include <stdint.h>
#include <stdio.h>

#include "abi.h"

static uint64_t cstr_len(const char *text) {
    uint64_t n = 0;
    while (text[n] != '\0') {
        n++;
    }
    return n;
}

static long fake_syscall0(long nr) {
    struct cpu_state cpu = {0};
    cpu.rax = (uint64_t)nr;
    fake_syscall_dispatch(&cpu);
    return (long)cpu.rax;
}

static long fake_syscall1(long nr, long arg0) {
    struct cpu_state cpu = {0};
    cpu.rax = (uint64_t)nr;

    /*
     * TODO:
     * Put arg0 in the ABI register used for syscall argument 0.
     */
    (void)arg0;

    fake_syscall_dispatch(&cpu);
    return (long)cpu.rax;
}

static long fake_syscall3(long nr, long arg0, long arg1, long arg2) {
    struct cpu_state cpu = {0};
    cpu.rax = (uint64_t)nr;

    /*
     * TODO:
     * Put arg0, arg1, and arg2 into the ABI registers.
     */
    (void)arg0;
    (void)arg1;
    (void)arg2;

    fake_syscall_dispatch(&cpu);
    return (long)cpu.rax;
}

int main(void) {
    const char *msg = "Lab 07 fake kernel write\n";

    long pid = fake_syscall0(SYS_FAKE_GETPID);
    printf("fake getpid returned %ld\n", pid);

    long wrote = fake_syscall3(SYS_FAKE_WRITE, 1, (long)msg, (long)cstr_len(msg));
    printf("fake write returned %ld\n", wrote);

    long exit_rc = fake_syscall1(SYS_FAKE_EXIT, 7);
    printf("fake exit returned %ld\n", exit_rc);

    return pid == 4242 && wrote == (long)cstr_len(msg) && exit_rc == 0 ? 0 : 1;
}

