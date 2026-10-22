#include <stdio.h>

#include "display.h"
#include "hardware.h"

char bmp_rom[BMP_ROM_SIZE];
char fb[FB_SIZE];

void render() {
    for (int r = 0; r < SCREEN_WIDTH; r++) {
        for (int c = 0; c < SCREEN_HEIGHT; c++) {
            int i = grid[r][c] & 0xFF;

            // DrawRectangle(c, r, 1, 1, GetColor(keycolor_maps[i].color_32)); 
        }
    }
}
