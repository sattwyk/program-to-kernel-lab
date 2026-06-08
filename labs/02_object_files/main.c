#include <stdio.h>

extern int my_add(int left, int right);

int main(void) {
    int result = my_add(20, 22);
    printf("my_add(20, 22) = %d\n", result);
    return result == 42 ? 0 : 1;
}

