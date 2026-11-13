#ifndef EXIT_H
#define EXIT_H

void exit_error(const char *message, int code);

void exit_out_of_memory(size_t size);

#endif