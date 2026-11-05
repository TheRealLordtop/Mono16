#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cpu.h"
#include "mem.h"

uint8_t mem[MEM_SIZE] = {0};

void mem_dump(int offset, int nbytes) 
{
    for (int i = offset; i < MEM_SIZE && i < offset + nbytes; i++) {
        if ((i - offset) % 32 == 0)
            printf("\n%04X: ", i);

        printf("%02X ", mem[i]);
    }

    printf("\n");
}

int mem_load(char *path, int offset) 
{
    FILE *fptr;
    char *data;
    long nread;
    long prog_size;

    fptr = fopen(path, "r");

    if (!fptr) {
        printf("CAN'T OPEN FILE %s\n", path);
        return 1;
    }

    fseek(fptr, 0L, SEEK_END);
    prog_size = ftell(fptr);

    if (prog_size > MEM_SIZE) {
        printf("PROGRAM SIZE EXCEEDS MEMORY SIZE");
        return 1;
    }

    rewind(fptr);

    data = calloc(prog_size, sizeof(char));
    
    if (!data)
        return 1;

    nread = fread(data, sizeof(char), prog_size, fptr); 

    if (nread != prog_size) {
        printf("FAILURE READING FILE: NOT ENOUGH BYTES\n");
        return 1;
    }

    memcpy(mem + offset, data, prog_size);

    free(data);

    fclose(fptr);
    
    return 0;
}

void mem_reset() 
{
    for (int i = 0; i < MEM_SIZE; i++)
        mem[i] = rand() & 0xFF;

    for (int i = MMIO_OFFSET; i < FRAMEBUFFER_OFFSET; i++)
        mem[i] = 0;

    for (int i = FIRMWARE_ROM_OFFSET; i < MEM_SIZE; i++)
        mem[i] = 0;



    mem_load("machine/firmware.bin", FIRMWARE_ROM_OFFSET);
    mem_load("machine/glyphs.bin", BITMAP_OFFSET);

    printf("FIRMWARE ROM MAPPED\n");
}





