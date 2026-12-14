#include <stdio.h>
#include <unistd.h>

#include "hardware.h"
#include "memory.h"

FILE *head;
uint8_t buffer[512];

void dsk_init() {
    head = fopen("machine/disk.img", "r+b");

    if (!head) {
        printf("CAN'T OPEN DSK\n");
        return;
    }

    printf("DSK: SUCCESFULLY CONNECTED\n");
    
    return;
}

void dsk_run() {
    uint16_t sector;

    while (1) {
        sector = mem[REG_DSK_SEC] | (mem[REG_DSK_SEC + 1] << 8);

        switch (mem[REG_DSK_CMD]) {
            case DSK_CMD_NONE:
                break;
            case DSK_CMD_READ:
                printf("DSK: READING FROM SECTOR %04X\n", sector);
                mem[REG_DSK_CMD] = DSK_CMD_NONE;
                mem[REG_DSK_STA] = DSK_STA_BUSY;
     
                fseek(head, sector * DSK_SEC_SIZE, SEEK_SET);
                fread(
                    mem + OFST_SB, 
                    sizeof(uint8_t), 
                    DSK_SEC_SIZE, 
                    head
                ); 

                usleep(100000);

                printf("DSK: READING DONE %04X\n", sector);
     
                mem[REG_DSK_STA] = DSK_STA_READY;
                break;
            case DSK_CMD_WRITE:
                printf("DSK: WRITING TO SECTOR %04X\n", sector);
                mem[REG_DSK_CMD] = DSK_CMD_NONE;
                mem[REG_DSK_STA] = DSK_STA_BUSY;
     
                fseek(head, sector * DSK_SEC_SIZE, SEEK_SET);
                fwrite(
                    mem + OFST_SB, 
                    sizeof(uint8_t), 
                    DSK_SEC_SIZE, 
                    head
                ); 

                fflush(head);

                printf("DSK: WRITING DONE %04X\n", sector);
                usleep(100000);
     
                mem[REG_DSK_STA] = DSK_STA_READY;
                break;
            default:
                break;
        }
    }

    usleep(1000);
}

void dsk_off() {
    fclose(head);
}
