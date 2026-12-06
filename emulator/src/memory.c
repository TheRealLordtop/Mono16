#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hardware.h"
#include "memory.h"

uint8_t mem[MEM_SIZE] = {0};

void mem_dump() 
{
    FILE *fptr;
    char path[] = "machine/memdump.bin";

    fptr = fopen(path, "w+b");

    if (!fptr) {
        printf("MEM: CAN'T OPEN FILE: %s\n", path);
        return;
    }

    fwrite(mem, 1, MEM_SIZE, fptr);
    printf("MEM: MEMORY DUMPED: %s\n", path);
}

int mem_load(char *path, int offset) 
{
    FILE *fptr;
    char *data;
    long nread;
    long prog_size;

    fptr = fopen(path, "r");

    if (!fptr) {
        printf("MEM: CAN'T OPEN FILE %s\n", path);
        return 1;
    }

    fseek(fptr, 0L, SEEK_END);
    prog_size = ftell(fptr);

    if (prog_size > MEM_SIZE) {
        printf("MEM: PROGRAM SIZE EXCEEDS MEMORY SIZE");
        return 1;
    }

    rewind(fptr);

    data = calloc(prog_size, sizeof(char));
    
    if (!data)
        return 1;

    nread = fread(data, sizeof(char), prog_size, fptr); 

    if (nread != prog_size) {
        printf("MEM: FAILURE READING FILE: NOT ENOUGH BYTES\n");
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

    for (int i = OFST_MMIO; i < OFST_FB; i++)
        mem[i] = 0;

    for (int i = OFST_FW; i < MEM_SIZE; i++)
        mem[i] = 0;



    mem_load("machine/firmware.bin", OFST_FW);
    mem_load("machine/bitmap_custom.bin", OFST_BMP);

    printf("MEM: FIRMWARE MAPPED\n");
}





