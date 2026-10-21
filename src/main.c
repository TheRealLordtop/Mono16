#include <stdio.h>

#include "emulator.h"
#include "raylib.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

int main(int argc, char **argv) {
    uint8_t *mem;
    uint16_t *regs;
    int err;
    int cpu_stop;

    if (argc < 2)
        return 1;

    mem = calloc(MEM_SIZE, sizeof(uint8_t));
    regs = calloc(16, sizeof(uint16_t));

    if (!mem)
        return 1;

    if (!regs)
        return 1;

    err = load_prog(argv[1], mem);

    if (err)
        return err;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "EMULATOR");

    while (!WindowShouldClose()) {
        BeginDrawing();

        cpu_stop = run_cpu(&mem, &regs);

        printf("CPU_STOP: %d\n", cpu_stop);

        if (cpu_stop)
            return 0;

        ClearBackground(BLACK);

        EndDrawing();
    }

    CloseWindow();

    free(mem);
    free(regs);
 
    return 0;
}

