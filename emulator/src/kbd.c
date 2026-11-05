#include <stdio.h>
#include <unistd.h>

#include "hdw.h"
#include "mem.h"
#include "kbd.h"
#include "raylib.h"
#include "cpu.h"

void kbd_run() {
    uint16_t key = GetKeyPressed();

    while (1) {
        key = GetKeyPressed();

        if (key) {
            // printf("PRESSED\n");
            mem[REG_KBD_STATUS] |= KBD_STATUS_PRESSED;

            mem[REG_KBD_CODE] = (key & 0xFF);
            mem[REG_KBD_CODE + 1] = (key >> 8);
        }

        usleep(1000);
    }
}
