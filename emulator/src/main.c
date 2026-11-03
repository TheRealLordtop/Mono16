#include <stdio.h>
#include <time.h>

#include "cpu.h"
#include "disk.h"
#include "hdw.h"
#include "gpu.h"
#include "kbd.h"
#include "raylib.h"

int scale = 2;

int main(int argc, char **argv) {
    int err = 0;
    int cpu_status;

    srand(time(NULL));

    err = printf("POWER ON\n");
    power_on();
    reset_cpu();

    connect_disk();

    SetTraceLogLevel(LOG_NONE); 

    // SetTargetFPS(360); 

    InitWindow(SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale, "EMULATOR");

    Font font = LoadFontEx("resources/fonts/Px437_IBM_EGA_8x8.ttf", 16, 0, 230);

    RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale);

    printf("RUNNING\n");

    while (!WindowShouldClose()) {
        send_key();

        cpu_status = run_cpu(cpu_status);

        run_disk();

        /*

        printf("\nMEMORY DUMP:\n");

        dump_mem(0xFE50, 8);

        printf("\nREGISTER DUMP:\n");

        dump_regs();

        */
        
        if (cpu_status == CPU_INVALID_INSN) {
            printf("INVALID INSTRUCTION\n");
            ClearBackground(BLACK);
            usleep(1000000);
            reset_cpu();
            cpu_status = CPU_RUNNING;
        }

        // usleep(100);

        BeginTextureMode(target);
            run_gpu(font, scale);
        EndTextureMode();
        
        BeginDrawing();
            DrawTexturePro(target.texture, 
                (Rectangle){0, 0, target.texture.width, -target.texture.height},
                (Rectangle){0, 0, SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale},
                (Vector2){0, 0}, 0.0f, WHITE
            );

        EndDrawing();
    }

    printf("\nMEMORY DUMP:\n");

    dump_mem(0xEFF0, 16);

    printf("\nREGISTER DUMP:\n");

    dump_regs();

    disconnect_disk();

    UnloadFont(font);

    CloseWindow();
 
    return 0;
}

