#ifndef CPU_H
#define CPU_H

#include <stdint.h>

#include "mem.h"

#define CPU_RUNNING 0
#define CPU_HALTED  1
#define CPU_ERROR   2

extern uint8_t mem[MEM_SIZE];
extern uint16_t regs[16];

void power_on();

void cpu_dump();

void cpu_reset();

void cpu_run();

#endif
