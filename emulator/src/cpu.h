#ifndef CPU_H
#define CPU_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "hdw.h"

extern uint8_t mem[MEM_SIZE];
extern uint16_t regs[16];

void dump_regs();

void dump_mem(int offset, int nbytes);

int load_to_mem(char *path, int offset);

void power_on();

void cpu_reset();

int cpu_run();

#endif
