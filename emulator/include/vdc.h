#ifndef VDC_H
#define VDC_H

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

#define TILE_ROWS 30
#define TILE_COLS 40
#define TILE_SIZE 8

void vdc_init(int user_scale, int user_monitor_width, int user_monitor_height);

void vdc_run();

void vdc_off();

#endif
