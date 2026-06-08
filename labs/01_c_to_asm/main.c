#include <stdio.h>
#include <unistd.h>

static int square(int value) {
    return value * value;
}

int main(void) {
    int input = 7;
    int result = square(input);

    puts("Lab 01: compiler output is ordinary assembly");
    printf("square(%d) = %d\n", input, result);

    /*
     * write is a libc function here. It may be a thin wrapper around the
     * syscall ABI, but this C source still calls a function named write.
     */
    write(1, "write reached through libc\n", 27);

    return 0;
}

