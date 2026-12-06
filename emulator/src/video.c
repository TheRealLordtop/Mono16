#include <stdio.h>
#include <string.h>

#include "hardware.h"
#include "video.h"
#include "processor.h"
#include "raylib.h"

typedef struct {
    uint8_t color_4;
    uint32_t color_32;
} color_map_t;

color_map_t color_map[] = {
    (color_map_t) {0b0000, 0x000000FF},
    (color_map_t) {0b0001, 0x000080FF},
    (color_map_t) {0b0010, 0x008000FF},
    (color_map_t) {0b0011, 0x008080FF},
    (color_map_t) {0b0100, 0x800000FF},
    (color_map_t) {0b0101, 0x800080FF},
    (color_map_t) {0b0110, 0x808000FF},
    (color_map_t) {0b0111, 0x808080FF},
    (color_map_t) {0b1000, 0x404040FF},
    (color_map_t) {0b1001, 0x0000FFFF},
    (color_map_t) {0b1010, 0x00FF00FF},
    (color_map_t) {0b1011, 0x00FFFFFF},
    (color_map_t) {0b1100, 0xFF0000FF},
    (color_map_t) {0b1101, 0xFF00FFFF},
    (color_map_t) {0b1110, 0xFFFF00FF},
    (color_map_t) {0b1111, 0xFFFFFFFF}
};

Color colors[16];
RenderTexture2D target;
Font font;
int scale;
int monitor_width, monitor_height, offset_x, offset_y;

void render_tile(int c, int r, Color bg, Color fg, uint8_t code) {
    uint64_t bitmap = 0;
    uint64_t mask = (1UL << 63);
    Color clr;

    memcpy(&bitmap, mem + OFST_BMP + 8 * code, 8);
 
    for (int y = 7; y >= 0; y--) {
        for (int x = 0; x < 8; x++) {     
            if (bitmap & mask)
                clr = fg;
            else
                clr = bg;

            DrawRectangle(
                (offset_x + c * TILE_SIZE * scale + x * scale), 
                (offset_y + r * TILE_SIZE * scale + y * scale), 
                scale, 
                scale, 
                clr
            ); 

            mask >>= 1;
        }
    }
}

void vdc_display() 
{
    uint16_t word = 0x0000;
    uint16_t addr = 0x0000;

    for (int r = 0; r < TILE_ROWS; r++) {
        for (int c = 0; c < TILE_COLS; c++) {     
            addr = OFST_FB + (c + TILE_COLS * r) * 2;
            word = (mem[addr + 1] << 8) | mem[addr];
            render_tile(
                    c, r, 
                    colors[(word >> 8) & 0xF], 
                    colors[word >> 12], 
                    (uint8_t) word
            );
            /*
            DrawRectangle(
                c * TILE_SIZE * scale, 
                r * TILE_SIZE * scale, 
                TILE_SIZE * scale, 
                TILE_SIZE * scale, 
                colors[(word >> 8) & 0xF]
            );
            DrawTextCodepoint(
                    font, 
                    (uint8_t) word, 
                    (Vector2) {c * TILE_SIZE * scale, r * TILE_SIZE * scale}, 
                    TILE_SIZE * scale, 
                    colors[word >> 12]
            );
            */
        }
    }
}

void vdc_init(int user_scale, int user_monitor_width, int user_monitor_height) {
    int monitor = GetCurrentMonitor();
    scale = user_scale;
    monitor_width = user_monitor_width;
    monitor_height = user_monitor_height;

    offset_x = (monitor_width - SCREEN_WIDTH * scale) / 2;
    offset_y = (monitor_height - SCREEN_HEIGHT * scale) / 2;

    for (int i = 0; i < 16; i++)
        colors[i] = GetColor(color_map[i].color_32);

    SetTraceLogLevel(LOG_NONE); 

    SetTargetFPS(60); 

    SetConfigFlags(FLAG_FULLSCREEN_MODE);

    InitWindow(SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale, "EMULATOR");

    HideCursor();
    // font = LoadFontEx("resources/fonts/Px437_IBM_EGA_8x8.ttf", 16, 0, 230);
}

void vdc_run() {
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(GetColor(0x404040FF));
            

            vdc_display();
        EndDrawing();
    }

    // UnloadFont(font);

    CloseWindow();

    mem_dump();

    printf("\nREGISTER DUMP:\n");

    cpu_dump();
 
}
