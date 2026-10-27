#include <stdio.h>
#include <unistd.h>

#include "hdw.h"
#include "mem.h"
#include "kbd.h"
#include "raylib.h"

void send_key() {
    uint8_t key = GetKeyPressed();

    if (key) {
        mem[REG_INT_DEV_STATUS] = INT_DEV_0;
        mem[REG_KBD_STATUS] |= KBD_STATUS_PRESSED;

        mem[REG_KBD_CODE] = key;
    } else {
        // mem[REG_KBD_CODE] = 0x00;

        // mem[REG_KBD_STATUS] &= ~(KBD_STATUS_PRESSED);
    }
}
