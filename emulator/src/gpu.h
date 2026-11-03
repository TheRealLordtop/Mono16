#ifndef GPU_H
#define GPU_H

#include <stdio.h>

#include "raylib.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

#define TILE_ROWS 30
#define TILE_COLS 40
#define TILE_SIZE 16

void poll_fb(Font font, int scale);

void run_gpu(Font font, int scale);

#endif
