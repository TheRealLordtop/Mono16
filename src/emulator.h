#ifndef EMULATOR_H
#define EMULATOR_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "hardware.h"

extern uint8_t mem[MEM_SIZE];

void dump_regs();

void dump_mem();

int load_to_mem(uint8_t *mem, char *path, int offset, int nbytes);

int run_cpu();

int load_prog(char *path, int nbytes);

#endif
