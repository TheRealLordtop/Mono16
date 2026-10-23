#include <stdio.h>

#include "emulator.h"
#include "raylib.h"
#include "display.h"

int main(int argc, char **argv) {
    int err = 0;
    int cpu_stop;

    if (argc < 2)
        return 1;

    err = load_prog(argv[1], 65536);

    if (err)
        return err;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "EMULATOR");

    while (!WindowShouldClose()) {
        BeginDrawing();

        cpu_stop = run_cpu();

        usleep(500000);

        printf("CPU_STOP: %d\n", cpu_stop);

        if (cpu_stop)
            return 0;

        ClearBackground(BLACK);

        EndDrawing();
    }

    CloseWindow();
 
    return 0;
}

