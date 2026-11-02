#include <stdio.h>
#include <time.h>

#include "cpu.h"
#include "disk.h"
#include "hdw.h"
#include "gpu.h"
#include "kbd.h"
#include "raylib.h"

int main(int argc, char **argv) {
    FILE *disk;
    int err = 0;
    int cpu_status;

    srand(time(NULL));

    err = printf("POWER ON\n");
    power_on();
    reset_cpu();

    SetTraceLogLevel(LOG_NONE); 

    // SetTargetFPS(360); 

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "EMULATOR");

    Font font = LoadFontEx("resources/fonts/Px437_IBM_EGA_8x8.ttf", 16, 0, 230);

    RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);

    printf("RUNNING\n");

    while (!WindowShouldClose()) {
        send_key();

        cpu_status = run_cpu(cpu_status);

        /*

        printf("\nMEMORY DUMP:\n");

        dump_mem(0xFF8C, 4);

        printf("\nREGISTER DUMP:\n");

        dump_regs();

        */
        
        if (cpu_status == CPU_INVALID_INSN) {
            printf("INVALID INSTRUCTION\n");
            ClearBackground(BLACK);
            usleep(3000000);
            reset_cpu();
            cpu_status = CPU_RUNNING;
        }

        // usleep(1000);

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

    dump_mem(0xF4A0, 16);

    dump_mem(0xFE45, 16);

    dump_mem(0xFF00, 255);
    
    printf("\nREGISTER DUMP:\n");

    dump_regs();

    UnloadFont(font);

    CloseWindow();
 
    return 0;
}

