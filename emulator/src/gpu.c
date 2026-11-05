#include "hdw.h"
#include "gpu.h"
#include "mem.h"
#include "cpu.h"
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

void init_colors() {
    for (int i = 0; i < 16; i++)
        colors[i] = GetColor(color_map[i].color_32);
}

void display_fb() {
    uint16_t word = 0x0000;
    uint16_t addr = 0x0000;

    for (int r = 0; r < TILE_ROWS; r++) {
        for (int c = 0; c < TILE_COLS; c++) {     
            addr = FB_OFFSET + (c + TILE_COLS * r) * 2;
            word = (mem[addr + 1] << 8) | mem[addr];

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
        }
    }
}

void gpu_init(int user_scale) {
    scale = user_scale;
    init_colors();
    SetTraceLogLevel(LOG_NONE); 

    SetTargetFPS(60); 
    InitWindow(SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale, "EMULATOR");

    font = LoadFontEx("resources/fonts/Px437_IBM_EGA_8x8.ttf", 16, 0, 230);
    target = LoadRenderTexture(SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale);
}

void gpu_run() {
    while (!WindowShouldClose()) {
        // BeginTextureMode(target);

            //display_fb();
          //  if (!(mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ENABLE)) {
          //    display_fb();
          //} else if ((mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ENABLE) && (mem[REG_GPU_CTRL] & GPU_CTRL_TRIGGER_ACTION)) {
          //    mem[REG_GPU_CTRL] &= ~(GPU_CTRL_TRIGGER_ACTION);

          //    display_fb();
          //}
        // EndTextureMode();
        
        BeginDrawing();
            ClearBackground(BLACK);

            display_fb();
            /*DrawTexturePro(target.texture, 
                (Rectangle){0, 0, target.texture.width, -target.texture.height},
                (Rectangle){0, 0, SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale},
                (Vector2){0, 0}, 0.0f, WHITE
            );*/
        EndDrawing();
    }

    UnloadFont(font);

    CloseWindow();

    printf("\nMEMORY DUMP:\n");

    dump_mem(0xF000, 512);
    dump_mem(0xF2A0, 512);
    dump_mem(0xFE00, 256);

    printf("\nREGISTER DUMP:\n");

    dump_regs();
 
}
