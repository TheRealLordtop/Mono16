#include <stdio.h>

#include "hdw.h"
#include "mem.h"

FILE* connect_disk() {
    FILE *fptr;

    fptr = fopen("machine/disk", "r+b");

    if (!fptr) {
        printf("CAN'T OPEN DISK\n");
        return NULL;
    }
    
    return fptr;
}

void load_from_disk(FILE *fptr) {
    uint8_t cmd = mem[REG_DISK_CMD];
    uint8_t data;

    if (cmd == DISK_CMD_IDLE)
        return;

    fseek(fptr, mem[REG_DISK_SECTOR], SEEK_SET);

    if (cmd == DISK_CMD_READ) { 
        mem[REG_DISK_STATUS] = DISK_STATUS_BUSY;
        fread(&data, sizeof(uint8_t), 1, fptr); 
        mem[REG_DISK_DATA] = data;
        mem[REG_DISK_STATUS] = DISK_STATUS_DONE;
    } else if (cmd == DISK_CMD_WRITE) {
        mem[REG_DISK_STATUS] = DISK_STATUS_BUSY;
        data = mem[REG_DISK_DATA];
        fwrite(&data, sizeof(uint8_t), 1, fptr); 
        mem[REG_DISK_STATUS] = DISK_STATUS_DONE;
    }
}

void diconnect_disk(FILE *fptr) {
    fclose(fptr);
}
