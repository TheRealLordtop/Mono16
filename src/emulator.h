#ifndef EMULATOR_H
#define EMULATOR_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "hardware.h"

extern uint8_t mem[MEM_SIZE];
extern uint16_t regs[16];

void dump_regs();

void dump_mem(int offset);

int load_to_mem(uint8_t *mem, char *path, int offset);

int run_cpu(int cpu_status);

int load_prog(char *path, int nbytes);

#endif
