#ifndef CPU_SIM_H
#define CPU_SIM_H

#include <stdint.h>

enum mode {
    USER_MODE,
    KERNEL_MODE
};

enum instruction {
    INS_NOP,
    INS_SYSCALL,
    INS_PRIVILEGED,
    INS_TIMER_TICK
};

enum trap_kind {
    TRAP_NONE,
    TRAP_SYSCALL,
    TRAP_PRIVILEGED,
    TRAP_TIMER
};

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

struct cpu {
    enum mode mode;
    struct cpu_state regs;
    uint64_t syscall_entry;
    uint64_t page_fault_entry;
    uint64_t timer_interrupt_entry;
    uint64_t saved_user_rip;
    enum trap_kind last_trap;
};

void cpu_init(struct cpu *cpu);
void cpu_execute(struct cpu *cpu, enum instruction instruction);
void cpu_return_to_user(struct cpu *cpu);
const char *cpu_mode_name(enum mode mode);
const char *cpu_trap_name(enum trap_kind trap);

#endif

