#ifndef MEM_H
#define MEM_H

#include <stdint.h>

#define MEM_SIZE 65536

#define MMIO_OFFSET          0xE000
#define FRAMEBUFFER_OFFSET   0xEBA0
#define BITMAP_OFFSET        0xF500
#define SECTOR_BUFFER_OFFSET 0xFD00
#define FIRMWARE_ROM_OFFSET  0xFF00

extern uint8_t mem[MEM_SIZE];

void mem_dump();

// void mem_dump(int offset, int nbytes);

int mem_load(char *path, int offset);

void mem_reset();

#endif
