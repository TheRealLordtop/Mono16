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
    (color_map_t) {0b0001, 0x00007FFF},
    (color_map_t) {0b0010, 0x007F00FF},
    (color_map_t) {0b0011, 0x007F7FFF},
    (color_map_t) {0b0100, 0x7F0000FF},
    (color_map_t) {0b0101, 0x7F007FFF},
    (color_map_t) {0b0110, 0x7F7F00FF},
    (color_map_t) {0b0111, 0x7F7F7FFF},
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

int convert_color_32(uint8_t color_8)
{
    uint8_t exp = (color_8 & 0xC0) >> 6;
    uint8_t chan = 0x07;
    uint8_t r, g, b;
    
    for (int i = 0; i < exp; i++, chan = (chan << 1) | 0x1);

    r = (((color_8 >> 4) & 0x3) << (exp + 3)) | chan;
    g = (((color_8 >> 2) & 0x3) << (exp + 3)) | chan;
    b = (((color_8 >> 0) & 0x3) << (exp + 3)) | chan;

    return (r << 24) | (g << 16) | (b << 8) | 0xFF;
}

void render_glyph(int c, int r, Color bg, Color fg, uint8_t code) 
{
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
                (offset_x + c * GLYPH_SIZE * scale + x * scale), 
                (offset_y + r * GLYPH_SIZE * scale + y * scale), 
                scale, 
                scale, 
                clr
            ); 

            mask >>= 1;
        }
    }
}

void vdc_display_glyphs() 
{
    uint16_t word = 0x0000;
    uint16_t addr = 0x0000;

    for (int r = 0; r < GLYPH_ROWS; r++) {
        for (int c = 0; c < GLYPH_COLS; c++) {     
            addr = OFST_FB + (c + GLYPH_COLS * r) * 2;
            word = (mem[addr + 1] << 8) | mem[addr];
            render_glyph(
                    c, r, 
                    colors[(word >> 8) & 0xF], 
                    colors[word >> 12], 
                    (uint8_t) word
            );
            /*
            DrawRectangle(
                c * GLYPH_SIZE * scale, 
                r * GLYPH_SIZE * scale, 
                GLYPH_SIZE * scale, 
                GLYPH_SIZE * scale, 
                colors[(word >> 8) & 0xF]
            );
            DrawTextCodepoint(
                    font, 
                    (uint8_t) word, 
                    (Vector2) {c * GLYPH_SIZE * scale, r * TILE_SIZE * scale}, 
                    GLYPH_SIZE * scale, 
                    colors[word >> 12]
            );
            */
        }
    }
}

void vdc_display_pixels() 
{
    uint16_t word = 0x0000;
    uint16_t addr = 0x0000;

    for (int r = 0; r < PIXEL_ROWS; r++) {
        for (int c = 0; c < PIXEL_COLS; c++) {     
            addr = OFST_FB + (c + PIXEL_COLS * r);
            DrawRectangle(
                (offset_x + c * PIXEL_SIZE * scale), 
                (offset_y + r * PIXEL_SIZE * scale), 
                scale * PIXEL_SIZE, 
                scale * PIXEL_SIZE, 
                GetColor(convert_color_32(mem[addr]))
            );
        }
    }
}

void vdc_init(int user_scale, int user_monitor_width, int user_monitor_height) 
{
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

void vdc_run() 
{
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(GetColor(0x202020FF));

            if (!(mem[REG_VDC_CTL] & VDC_CTL_MODE_PIXEL))
                vdc_display_glyphs();
            else
                vdc_display_pixels();

        EndDrawing();
    }

    // UnloadFont(font);

    CloseWindow();

    mem_dump();

    printf("\nREGISTER DUMP:\n");

    cpu_dump();
 
}
