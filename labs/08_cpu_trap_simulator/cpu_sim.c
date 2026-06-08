#include "cpu_sim.h"

void cpu_init(struct cpu *cpu) {
    cpu->mode = USER_MODE;
    cpu->regs.rax = 0;
    cpu->regs.rdi = 0;
    cpu->regs.rsi = 0;
    cpu->regs.rdx = 0;
    cpu->regs.r10 = 0;
    cpu->regs.r8 = 0;
    cpu->regs.r9 = 0;
    cpu->regs.rip = 0x400000;
    cpu->regs.rsp = 0x7fffffffe000;
    cpu->regs.flags = 0;
    cpu->syscall_entry = 0xffffffff80001000;
    cpu->page_fault_entry = 0xffffffff80002000;
    cpu->timer_interrupt_entry = 0xffffffff80003000;
    cpu->saved_user_rip = 0;
    cpu->last_trap = TRAP_NONE;
}

void cpu_execute(struct cpu *cpu, enum instruction instruction) {
    switch (instruction) {
    case INS_NOP:
        cpu->regs.rip += 1;
        cpu->last_trap = TRAP_NONE;
        break;

    case INS_SYSCALL:
        /*
         * TODO:
         * Model the CPU side of syscall:
         *   save the user rip,
         *   switch to KERNEL_MODE,
         *   jump to syscall_entry,
         *   remember TRAP_SYSCALL.
         */
        cpu->last_trap = TRAP_SYSCALL;
        break;

    case INS_PRIVILEGED:
        /*
         * TODO:
         * If this instruction runs in USER_MODE, it should trap to a kernel
         * fault handler. If already in KERNEL_MODE, let it succeed.
         */
        cpu->last_trap = TRAP_PRIVILEGED;
        break;

    case INS_TIMER_TICK:
        /*
         * TODO:
         * A timer interrupt can happen between user instructions. Model it as
         * a transition to timer_interrupt_entry in KERNEL_MODE.
         */
        cpu->last_trap = TRAP_TIMER;
        break;
    }
}

void cpu_return_to_user(struct cpu *cpu) {
    /*
     * TODO:
     * Model sysret/iret-style return:
     *   restore saved_user_rip,
     *   switch to USER_MODE,
     *   clear the trap.
     */
    (void)cpu;
}

const char *cpu_mode_name(enum mode mode) {
    return mode == USER_MODE ? "user" : "kernel";
}

const char *cpu_trap_name(enum trap_kind trap) {
    switch (trap) {
    case TRAP_NONE:
        return "none";
    case TRAP_SYSCALL:
        return "syscall";
    case TRAP_PRIVILEGED:
        return "privileged";
    case TRAP_TIMER:
        return "timer";
    }
    return "unknown";
}

