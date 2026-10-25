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
    err = load_to_mem(mem, argv[1], 0x0000);
    /*
    memset(mem, 0x00, MEM_SIZE);
    
    mem[0x00] = 0x20;
    mem[0x01] = 0x00;
    mem[0x02] = 0x00;
    mem[0x03] = 0x01;

    mem[0x04] = 0x21;
    mem[0x05] = 0x00;
    mem[0x06] = 0x00;
    mem[0x07] = 0x01;

    mem[0x08] = 0x22;
    mem[0x09] = 0x00;
    mem[0x0A] = 0x00;
    mem[0x0B] = 0x10;

    mem[0x0C] = 0x50;
    mem[0x0D] = 0x01;
    mem[0x0E] = 0x00;
    mem[0x0F] = 0x00;

    mem[0x10] = 0x63;
    mem[0x11] = 0x20;
    mem[0x12] = 0x00;
    mem[0x13] = 0x20;

    mem[0x14] = 0xF0;
    mem[0x15] = 0x00;
    mem[0x16] = 0x00;
    mem[0x17] = 0xC1;

    mem[0x18] = 0x2D;
    mem[0x19] = 0x00;
    mem[0x1A] = 0x00;
    mem[0x1B] = 0x0C;
    */

    if (err) {
        printf("ERROR: LOADING INTO MEMORY FAILED...\n");
        return err;
    }

    printf("LOADING BITMAP ROM INTO MEMORY...\n");
    err = load_to_mem(mem, "bitmap.rom", BMP_ROM_OFFSET);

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

        // display();

        // usleep(100000);

        ClearBackground(BLACK);

        EndDrawing();
    }

    CloseWindow();
 
    return 0;
}

