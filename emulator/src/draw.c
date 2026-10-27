#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "raylib.h"

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 320
#define SCALE 40
#define TILE_ROWS 8
#define TILE_COLS 8
#define TILE_SIZE 32

#define FPS 60
#define REFRESH_USEC (int) (((double) 1 / FPS) * 1000000)

uint8_t grid[TILE_ROWS][TILE_COLS];
uint8_t fmt_tile[TILE_SIZE];

int failed = 0;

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
int tile_code = 0;
char tile_code_str[3];

void format_grid()
{
    uint8_t fmt_row[4];

    for (int r = 0; r < TILE_ROWS; r++) {

        for (int c = 0; c < TILE_COLS; c += 2) {
            int i1 = grid[r][c + 0] & 0x0F;
            int i2 = grid[r][c + 1] & 0x0F;

            uint8_t pixel1 = keycolor_maps[i1].color_4 & 0x0F;
            uint8_t pixel2 = keycolor_maps[i2].color_4 & 0x0F;

            uint8_t byte = (pixel1 << 4) | pixel2;

            fmt_row[c >> 1] = byte;
        }

        memcpy(fmt_tile + (r << 2), fmt_row, 4);
    }
}

void print_fmt_tile() 
{
    if (!fmt_tile)
        return;

    for (int i = 0; i < TILE_SIZE; i++)
        printf("%02X ", fmt_tile[i]);

    printf("\n");
}

void draw_grid()
{
    for (int r = 0; r < TILE_ROWS; r++) {
        for (int c = 0; c < TILE_COLS; c++) {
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
            if (y >= 0 && y < TILE_ROWS && x >= 0 && x < TILE_COLS) {
                DrawRectangle(x * SCALE, y * SCALE, SCALE, SCALE, GetColor(keycolor_maps[cur_color_i].color_32));
                
                if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    grid[y][x] = cur_color_i & 0x0F;
            }
        }
    }
}

int parse_hex(char* num_str, int* num_ptr) {
    int num = 0;
    int str_len = strlen(num_str);

    for (int i = str_len - 1, j = 0; i >= 0; i--, j++) {
        char c = num_str[i];

        if (c >= '0' && c <= '9') {
            num += (1 << 4 * j) * (c - '0');
        } else if (c >= 'A' && c <= 'F') {
            num += (1 << 4 * j) * (c - 'A' + 10);
        } else {
            return 1;
        }
    }
    
    *num_ptr = num;

    return 0;
}

int handle_user_tile_code() {
    int err = 0;
    int c, i = 0;

    printf("CODE: ");
    fgets(tile_code_str, 3, stdin);

    while ((c = getchar()) != '\n' && c != EOF && i < 2)
        tile_code_str[i] = c;

    tile_code_str[2] = '\0';

    err = parse_hex(tile_code_str, &tile_code);

    if (err) {
        printf("PARSE ERROR. PARSED: %d\n", tile_code);

        return 1;
    }
    
    printf("PARSED SUCCESSFULLY. PARSED: %d\n", tile_code);

    return 0;
}

int store_bitmap() {
    FILE *fptr;
    int offset = (tile_code & 0xFF) * TILE_SIZE;
    printf("%04X\n", offset);

    fptr = fopen("bitmap.rom", "r+b");

    if (!fptr)
        return 1;

    fseek(fptr, offset, SEEK_SET);

    fwrite(fmt_tile, sizeof(char), TILE_SIZE, fptr); 

    fclose(fptr);
    
    return 0;
}

void handle_keyboard() 
{
    for (int i = 0; i < 16; i++) {
        if (IsKeyPressed(keycolor_maps[i].key))
            cur_color_i = i;
    }

    if (IsKeyPressed(KEY_ENTER)) {
        format_grid();
        print_fmt_tile();

        if (!handle_user_tile_code())
            failed = store_bitmap();
    }

}

int main(int argc, char **argv)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "DRAW");

    while (!WindowShouldClose() && !failed) {
        BeginDrawing();
            ClearBackground(GetColor(0x000000));

            draw_grid();
            handle_mouse();
            handle_keyboard();
            
            usleep(REFRESH_USEC);
        EndDrawing();
    }

    printf("FAILED: %d\n", failed);

    CloseWindow();

    return 0;
}
