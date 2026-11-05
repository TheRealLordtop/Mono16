#ifndef HARDWARE_H
#define HARDWARE_H

// MMIO Registers
#define REG_GPU_CTRL       0xFE00
#define REG_GPU_TILE_ROW   0xFE01
#define REG_GPU_TILE_COL   0xFE02
#define REG_GPU_TILE_COLOR 0xFE03
#define REG_GPU_TILE_CODE  0xFE05


// MMIO Register flags

#define GPU_CTRL_TRIGGER_ENABLE    0b00000010
#define GPU_CTRL_TRIGGER_ACTION    0b00000001


#endif

