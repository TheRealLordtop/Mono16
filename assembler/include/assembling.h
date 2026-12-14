#ifndef ASSEMBLING_H
#define ASSEMBLING_H

#include <stdint.h>


char* assemble(char **lines, int line_count, uint16_t code_addr, int *binary_size_ptr);

#endif
