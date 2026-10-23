#include <stdio.h>

#include "display.h"
#include "emulator.h"
#include "hardware.h"
#include "raylib.h"

int main(int argc, char **argv) {
    int err = 0;
    int cpu_stop;

    if (argc < 2) {
        printf("ERROR: NOT ENOUGH ARGUMENTS...\n");
        return 1;
    }

    printf("LOADING PROGRAM INTO MEMORY...\n");
    err = load_to_mem(mem, argv[1], 0x0000, 0x0022);

    if (err) {
        printf("ERROR: LOADING INTO MEMORY FAILED...\n");
        return err;
    }

    printf("LOADING BITMAP ROM INTO MEMORY...\n");
    err = load_to_mem(mem, "bitmap.rom", BMP_ROM_OFFSET, BMP_ROM_SIZE);

    if (err) {
        printf("ERROR: LOADING INTO MEMORY FAILED...\n");
        return err;
    }

    SetTraceLogLevel(LOG_NONE); 

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "EMULATOR");

    while (!WindowShouldClose()) {
        BeginDrawing();

        cpu_stop = run_cpu();

        printf("CPU_STOP: %d\n", cpu_stop);

        if (cpu_stop)
            return 0;

        display();

        ClearBackground(BLACK);

        EndDrawing();
    }

    CloseWindow();
 
    return 0;
}

