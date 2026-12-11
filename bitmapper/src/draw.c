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
#define TILE_SIZE 8

#define FPS 60
#define REFRESH_USEC (int) (((double) 1 / FPS) * 1000000)

uint8_t grid[TILE_ROWS][TILE_COLS];
uint64_t bitmap = 0;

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

void format_bitmap() {
    bitmap = 0UL;
    uint64_t mask = 0x8000000000000000UL;

    for (int y = 7; y >= 0; y--) {
        for (int x = 0; x < 8; x++) {     
            printf("X: %02X Y: %02X GRID: %02X MSK: %08LX\n", x, y, mask);

            if (grid[y][x]) {
                bitmap |= mask;
            }

            mask >>= 1;
        }
    }
}

void print_bitmap() 
{
    printf("BITMAP: %08LX\n", bitmap);
}

/*void draw_grid()
{
    for (int r = 0; r < TILE_ROWS; r++) {
        for (int c = 0; c < TILE_COLS; c++) {
            int i = grid[r][c] & 0xFF;

            DrawRectangle(c * SCALE, r * SCALE, SCALE, SCALE, GetColor(keycolor_maps[i].color_32)); 
        }
    }
}*/

int convert_color_32(uint8_t color_8)
{
    uint8_t exp = (color_8 & 0xC0) >> 6;
    uint8_t chan = 0x07;
    uint8_t r, g, b;
    
    for (int i = 0; i < exp; i++, chan = (chan << 1) | 0x1);

    r = (((color_8 >> 4) & 0x3) << (exp + 3)) | chan;
    g = (((color_8 >> 2) & 0x3) << (exp + 3)) | chan;
    b = (((color_8 >> 0) & 0x3) << (exp + 3)) | chan;

    printf("r: %02X\n", r);
    printf("g: %02X\n", g);
    printf("b: %02X\n", b);

    return (r << 24) | (g << 16) | (b << 8) | 0xFF;
}

void draw_grid()
{

    for (int r = 0; r < 16; r++) {
        for (int c = 0; c < 16; c++) {
            int color_32 = convert_color_32((uint8_t) (r << 4) | c);
            printf("%02X %08X\n\n", (r << 4) | c, color_32);

            DrawRectangle(c * 20, r * 20, 20, 20, GetColor(color_32)); 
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
                // DrawRectangle(x * SCALE, y * SCALE, SCALE, SCALE, GetColor(keycolor_maps[cur_color_i].color_32));
                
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

    fptr = fopen("machine/bitmap_test.bin", "r+b");

    if (!fptr)
        return 1;

    fseek(fptr, offset, SEEK_SET);

    fwrite(&bitmap, 1, TILE_SIZE, fptr); 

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
        format_bitmap();
        print_bitmap();

        if (!handle_user_tile_code())
            failed = store_bitmap();
    }

}

int main(int argc, char **argv)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "DRAW");

    SetTraceLogLevel(LOG_NONE); 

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
