#include <stdio.h>
#include <unistd.h>

#include "hdw.h"
#include "mem.h"
#include "kbd.h"
#include "raylib.h"
#include "cpu.h"

void send_key() {
    uint16_t key = GetKeyPressed();

    if (key) {
        mem[REG_KBD_STATUS] |= KBD_STATUS_PRESSED;

        mem[REG_KBD_CODE] = (key & 0xFF);
        mem[REG_KBD_CODE + 1] = (key >> 8);
    } else {
        // mem[REG_KBD_CODE] = 0x00;

        // mem[REG_KBD_STATUS] &= ~(KBD_STATUS_PRESSED);
    }
}
