#include <stdio.h>
#include <unistd.h>

#include "hardware.h"
#include "memory.h"
#include "raylib.h"

void kbd_run() {
    uint16_t key = GetKeyPressed();

    while (1) {
        key = GetKeyPressed();

        if (key) {
            mem[REG_KBD_STA] |= KBD_STA_PRESSED;

            mem[REG_KBD_CODE] = (key & 0xFF);
            mem[REG_KBD_CODE + 1] = (key >> 8);
        }

        usleep(100);
    }
}
