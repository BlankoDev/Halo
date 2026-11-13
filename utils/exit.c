#include <stdio.h>
#include <stdlib.h>

void exit_error(const char *message, int code) {
    fprintf(stderr, "error: %s", message);
    fflush(stderr);
    exit(code);
}

void exit_out_of_memory(size_t size) {
    fprintf(stderr, "fatal: out of memory (%zu bytes requested)\n", size);
    fflush(stderr);
    exit(EXIT_FAILURE);
}