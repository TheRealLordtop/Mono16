#include <stdio.h>

#include "cpu.h"
#include "hdw.h"
#include "mem.h"

FILE *head;
uint8_t buffer[512];

int dsk_init() {
    head = fopen("machine/disk.img", "r+b");

    if (!head) {
        printf("CAN'T OPEN DISK\n");
        return 1;
    }

    printf("DISK SUCCESFULLY CONNECTED\n");
    
    return 0;
}

void dsk_run() {
    uint16_t sector;

    while (1) {
        sector = mem[REG_DISK_SEC] | (mem[REG_DISK_SEC + 1] << 8);

        switch (mem[REG_DISK_CMD]) {
            case DISK_CMD_NONE:
                break;
            case DISK_CMD_READ:
                printf("READING FROM SECTOR %04X\n", sector);
                mem[REG_DISK_CMD] = DISK_CMD_NONE;
                mem[REG_DISK_STA] = DISK_STATUS_BUSY;
     
                fseek(head, sector * DISK_SECTOR_SIZE, SEEK_SET);
                fread(mem + SB_OFFSET, sizeof(uint8_t), DISK_SECTOR_SIZE, head); 
     
                mem[REG_DISK_STA] = DISK_STATUS_READY;
                break;
            case DISK_CMD_WRITE:
                printf("WRITING TO SECTOR %04X\n", sector);
                mem[REG_DISK_CMD] = DISK_CMD_NONE;
                mem[REG_DISK_STA] = DISK_STATUS_BUSY;
     
                fseek(head, sector * DISK_SECTOR_SIZE, SEEK_SET);
                fwrite(mem + SB_OFFSET, sizeof(uint8_t), DISK_SECTOR_SIZE, head); 
     
                mem[REG_DISK_STA] = DISK_STATUS_READY;
                break;
            default:
                break;
        }
    }

    usleep(10);
}

void dsk_off() {
    fclose(head);
}
