#include "raw_syscall.h"

int main(void) {
    (void)raw_syscall1(LAB_SYS_exit, 17);
    return 1;
}

