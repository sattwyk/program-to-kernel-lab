#include <stdio.h>

#include "cpu_sim.h"

static void print_cpu(const char *label, const struct cpu *cpu) {
    printf("%s: mode=%s rip=0x%llx trap=%s saved=0x%llx\n",
           label,
           cpu_mode_name(cpu->mode),
           (unsigned long long)cpu->regs.rip,
           cpu_trap_name(cpu->last_trap),
           (unsigned long long)cpu->saved_user_rip);
}

int main(void) {
    struct cpu cpu;
    cpu_init(&cpu);

    print_cpu("initial", &cpu);

    cpu_execute(&cpu, INS_SYSCALL);
    print_cpu("after syscall", &cpu);

    cpu_return_to_user(&cpu);
    print_cpu("after return", &cpu);

    cpu_execute(&cpu, INS_PRIVILEGED);
    print_cpu("after privileged instruction", &cpu);

    cpu_return_to_user(&cpu);
    cpu_execute(&cpu, INS_TIMER_TICK);
    print_cpu("after timer", &cpu);

    return 0;
}

