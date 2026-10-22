#ifndef EMULATOR_H
#define EMULATOR_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "hardware.h"

void dump_regs();

void dump_mem();

int run_cpu();

int load_prog(char *path, int nbytes);

#endif
