#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    char *heap_buffer = malloc(128);
    if (heap_buffer == NULL) {
        perror("malloc");
        return 1;
    }

    printf("Lab 03: source calls %s functions\n", "libc");

    int fd = open("../sandbox/lab03_input.txt", O_RDONLY);
    if (fd < 0) {
        perror("open");
        free(heap_buffer);
        return 1;
    }

    ssize_t nread = read(fd, heap_buffer, 127);
    if (nread < 0) {
        perror("read");
        close(fd);
        free(heap_buffer);
        return 1;
    }

    heap_buffer[nread] = '\0';
    write(1, heap_buffer, (size_t)nread);

    close(fd);
    free(heap_buffer);
    return 0;
}
