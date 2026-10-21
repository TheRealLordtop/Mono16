#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "raylib.h"

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 320
#define SCALE 40

#define FPS 60
#define REFRESH_USEC (int) (((double) 1 / FPS) * 1000000)

uint8_t **grid;
uint8_t *fmt_tile;

typedef struct {
    int key;
    uint8_t color_4;
    uint32_t color_32;
} keycolor_map_t;

keycolor_map_t keycolor_maps[] = {
    (keycolor_map_t) {KEY_ZERO,  0b0000, 0x000000FF},
    (keycolor_map_t) {KEY_ONE,   0b0100, 0x800000FF},
    (keycolor_map_t) {KEY_TWO,   0b0010, 0x008000FF},
    (keycolor_map_t) {KEY_THREE, 0b0001, 0x000080FF},
    (keycolor_map_t) {KEY_FOUR,  0b0011, 0x008080FF},
    (keycolor_map_t) {KEY_FIVE,  0b0101, 0x800080FF},
    (keycolor_map_t) {KEY_SIX,   0b0110, 0x808000FF},
    (keycolor_map_t) {KEY_SEVEN, 0b0111, 0x808080FF},
    (keycolor_map_t) {KEY_EIGHT, 0b1000, 0x000000FF},
    (keycolor_map_t) {KEY_NINE,  0b1100, 0xFF0000FF},
    (keycolor_map_t) {KEY_A,     0b1010, 0x00FF00FF},
    (keycolor_map_t) {KEY_B,     0b1001, 0x0000FFFF},
    (keycolor_map_t) {KEY_C,     0b1011, 0x00FFFFFF},
    (keycolor_map_t) {KEY_D,     0b1101, 0xFF00FFFF},
    (keycolor_map_t) {KEY_E,     0b1110, 0xFFFF00FF},
    (keycolor_map_t) {KEY_F,     0b1111, 0xFFFFFFFF}
};

uint8_t cur_color_i = 7;

uint8_t* format_grid()
{
    uint8_t *fmt_tile = calloc(32, sizeof(uint8_t*));
    uint8_t fmt_row[4];

    if (!fmt_tile)
        return NULL;

    for (int r = 0; r < 8; r++) {

        for (int c = 0; c < 8; c += 2) {
            int i1 = grid[r][c + 0] & 0x0F;
            int i2 = grid[r][c + 1] & 0x0F;

            uint8_t pixel1 = keycolor_maps[i1].color_4 & 0x0F;
            uint8_t pixel2 = keycolor_maps[i2].color_4 & 0x0F;

            uint8_t byte = (pixel1 << 4) | pixel2;

            fmt_row[c >> 1] = byte;
        }

        memcpy(fmt_tile + (r << 2), fmt_row, 4);
    }

    return fmt_tile;
}

void print_fmt_tile() {
    if (!fmt_tile)
        return;

    for (int i = 0; i < 32; i++)
        printf("%02X ", fmt_tile[i]);

    printf("\n");
}

void draw_grid()
{
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            int i = grid[r][c] & 0xFF;

            DrawRectangle(c * SCALE, r * SCALE, SCALE, SCALE, GetColor(keycolor_maps[i].color_32)); 
        }
    }
}

void handle_mouse() 
{
    int xpos = GetMouseX(); 
    int ypos = GetMouseY(); 
    int c = xpos / SCALE;
    int r = ypos / SCALE;

    for (int y = r; y < r + 1; y++) {
        for (int x = c; x < c + 1; x++) {
            if (y >= 0 && y < 8 && x >= 0 && x < 8) {
                DrawRectangle(x * SCALE, y * SCALE, SCALE, SCALE, GetColor(keycolor_maps[cur_color_i].color_32));
                
                if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    grid[y][x] = cur_color_i & 0x0F;
            }
        }
    }
}

void handle_keyboard() 
{
    for (int i = 0; i < 16; i++) {
        if (IsKeyPressed(keycolor_maps[i].key))
            cur_color_i = i;
    }

    if (IsKeyPressed(KEY_ENTER)) {
        fmt_tile = format_grid();
        print_fmt_tile();
    }

}



int main(int argc, char **argv)
{
    grid = calloc(8, sizeof(uint8_t*));

    if (!grid)
        return 1;

    for (int i = 0; i < 8; i++) {
        uint8_t *row = calloc(8, sizeof(uint8_t));

        if (!row)
            return 1;

        grid[i] = row;
    }


    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "DRAW");

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(GetColor(0x000000));

            draw_grid();
            handle_mouse();
            handle_keyboard();
            
            usleep(REFRESH_USEC);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
