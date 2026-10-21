#ifndef EMULATOR_H
#define EMULATOR_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "hardware.h"

void dump_regs(uint16_t *regs);

void dump_mem(uint8_t *mem);

int run_cpu(uint8_t **mem_ptr, uint16_t **regs_ptr);

int load_prog(char *path, uint8_t *mem);

#endif
