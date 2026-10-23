#include <stdio.h>

#include "emulator.h"
#include "display.h"
#include "raylib.h"
#include "hardware.h"

char* convert_tile(char *raw, int *x_ptr, int *y_ptr) {
     
}

void display() 
{
    DrawRectangle(0, 0, 100, 100, GetColor(0xFF0000FF)); 
    /*
    for (int r = 0; r < SCREEN_WIDTH; r++) {
        for (int c = 0; c < SCREEN_HEIGHT; c++) {
            DrawRectangle(c, r, 100, 100, GetColor(0xFF0000FF)); 
        }
    }*/
}
