#include <stdio.h>

#define DSK_SECTOR_SIZE 512

#define REG_DSK_CMD 0xE010
#define REG_DSK_STA 0xE011
#define REG_DSK_SEC 0xE012

#define DSK_STA_READY 0x00
#define DSK_STA_BUSY  0x01

#define DSK_CMD_NONE  0x00
#define DSK_CMD_READ  0x01
#define DSK_CMD_WRITE 0x02

void dsk_init();

void dsk_run();

void dsk_off();
