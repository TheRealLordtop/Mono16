#ifndef VDC_H
#define VDC_H

#define GLYPH_ROWS 32
#define GLYPH_COLS 32
#define GLYPH_SIZE 8

#define PIXEL_ROWS 64
#define PIXEL_COLS 64
#define PIXEL_SIZE 4

#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 256

void vdc_init(int user_scale, int user_monitor_width, int user_monitor_height);

void vdc_run();

void vdc_off();

#endif
