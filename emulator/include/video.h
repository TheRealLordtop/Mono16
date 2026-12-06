#ifndef VDC_H
#define VDC_H

#define TILE_ROWS 32
#define TILE_COLS 32
#define TILE_SIZE 8

#define SCREEN_WIDTH (TILE_SIZE * TILE_COLS)
#define SCREEN_HEIGHT (TILE_SIZE * TILE_ROWS)

void vdc_init(int user_scale, int user_monitor_width, int user_monitor_height);

void vdc_run();

void vdc_off();

#endif
