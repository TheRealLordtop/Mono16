#ifndef VDC_H
#define VDC_H

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

#define TILE_ROWS 30
#define TILE_COLS 40
#define TILE_SIZE 16

#define REG_VDC_CTL 0xE000

void vdc_init(int user_scale);

void vdc_run();

void vdc_off();

#endif
