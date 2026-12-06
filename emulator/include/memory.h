#ifndef MEM_H
#define MEM_H

#include <stdint.h>

#define MEM_SIZE 65536

extern uint8_t mem[MEM_SIZE];

void mem_dump();

int mem_load(char *path, int offset);

void mem_reset();

#endif
