#include <stdio.h>

#include "emulator.h"
#include "display.h"
#include "raylib.h"
#include "hardware.h"

typedef struct {
    uint8_t color_4;
    uint32_t color_32;
} color_map_t;

color_map_t color_maps[] = {
    (color_map_t) {0b0000, 0x000000FF},
    (color_map_t) {0b0100, 0x800000FF},
    (color_map_t) {0b0010, 0x008000FF},
    (color_map_t) {0b0001, 0x000080FF},
    (color_map_t) {0b0011, 0x008080FF},
    (color_map_t) {0b0101, 0x800080FF},
    (color_map_t) {0b0110, 0x808000FF},
    (color_map_t) {0b0111, 0x808080FF},
    (color_map_t) {0b1000, 0x404040FF},
    (color_map_t) {0b1100, 0xFF0000FF},
    (color_map_t) {0b1010, 0x00FF00FF},
    (color_map_t) {0b1001, 0x0000FFFF},
    (color_map_t) {0b1011, 0x00FFFFFF},
    (color_map_t) {0b1101, 0xFF00FFFF},
    (color_map_t) {0b1110, 0xFFFF00FF},
    (color_map_t) {0b1111, 0xFFFFFFFF}
};

Color lookup_color(uint8_t nibble) {
    for (int i = 0; i < 16; i++) {
        if (nibble == color_maps[i].color_4) {
            return GetColor(color_maps[i].color_32);
        }
    }

    return WHITE;
}

void put_tile(Font font) {
    DrawRectangle(mem[REG_GPU_TILE_COL] * TILE_SIZE, mem[REG_GPU_TILE_ROW] * TILE_SIZE, TILE_SIZE, TILE_SIZE, lookup_color(mem[REG_GPU_TILE_COLOR]));
    DrawTextCodepoint(font, (uint8_t) mem[REG_GPU_TILE_CODE], (Vector2) {mem[REG_GPU_TILE_COL] * TILE_SIZE, mem[REG_GPU_TILE_ROW] * TILE_SIZE}, TILE_SIZE, lookup_color(mem[REG_GPU_TILE_COLOR] >> 4));
}

void poll_fb(Font font) {
    uint16_t word = 0x0000;
    uint16_t addr = 0x0000;

    for (int r = 0; r < TILE_ROWS; r++) {
        for (int c = 0; c < TILE_COLS; c++) {     
            addr = FB_OFFSET + (c + TILE_COLS * r) * 2;
            word = (mem[addr + 1] << 8) | mem[addr];
            DrawRectangle(c * TILE_SIZE, r * TILE_SIZE, TILE_SIZE, TILE_SIZE, lookup_color((word >> 8) & 0xF));
            DrawTextCodepoint(font, (uint8_t) word, (Vector2) {c * TILE_SIZE, r * TILE_SIZE}, TILE_SIZE, lookup_color(word >> 12));
        }
    }
}

void run_gpu(Font font) 
{

    if ((mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ENABLE) && !(mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ACTION))
        return;

    if ((mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ENABLE) && (mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ACTION)) {
        mem[REG_GPU_CTRL] &= ~(GPU_CTRL_TRIGGER_ACTION);


        if (mem[REG_GPU_CTRL] & GPU_CTRL_ACCEL_MODE_ENABLE)
            put_tile(font);
        else
            poll_fb(font);

        return;
    }

    if (!(mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ENABLE)) {
        if (mem[REG_GPU_CTRL] & GPU_CTRL_ACCEL_MODE_ENABLE)
            put_tile(font);
        else
            poll_fb(font);
    }
}
