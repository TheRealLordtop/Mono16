#include <stdio.h>

#include "display.h"
#include "emulator.h"
#include "hardware.h"
#include "raylib.h"

int main(int argc, char **argv) {
    int err = 0;
    int cpu_status;

    if (argc < 2) {
        printf("ERROR: NOT ENOUGH ARGUMENTS...\n");
        return 1;
    }

    printf("LOADING PROGRAM INTO MEMORY...\n");
    err = load_to_mem(mem, argv[1], 0x0000);

    if (err) {
        printf("ERROR: LOADING INTO MEMORY FAILED...\n");
        return err;
    }

    SetTraceLogLevel(LOG_NONE); 

    // SetTargetFPS(360); 

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "EMULATOR");

    Font font = LoadFontEx("resources/fonts/Px437_IBM_EGA_8x8.ttf", 16, 0, 230);

    RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);

    while (!WindowShouldClose()) {
        cpu_status = run_cpu(cpu_status);

        if (cpu_status == CPU_INVALID_INSN) {
            printf("INVALID INSTRUCTION\n");
            break;
        }

        BeginTextureMode(target);
            run_gpu(font);
        EndTextureMode();
        
        BeginDrawing();
            DrawTexturePro(target.texture, 
                (Rectangle){0, 0, target.texture.width, -target.texture.height},
                (Rectangle){0, 0, SCREEN_WIDTH, SCREEN_HEIGHT},
                (Vector2){0, 0}, 0.0f, WHITE
            );

        EndDrawing();
    }

    printf("\nMEMORY DUMP:\n");

    dump_mem(0xFE80);
    
    printf("\nREGISTER DUMP:\n");

    dump_regs();

    UnloadFont(font);

    CloseWindow();
 
    return 0;
}

