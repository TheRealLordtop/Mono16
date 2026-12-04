#ifndef ASSEMBLING_H
#define ASSEMBLING_H

#include <stdint.h>

int set_var(char *str, uint16_t val);

int get_code_line_count(char **lines, int line_count);

char** extract_code_lines(char **lines, int line_count, int *code_line_count_ptr, uint16_t *code_addr_ptr);

char* generate_code(char **lines, int line_count, int *code_size_ptr, uint16_t offset);

#endif
