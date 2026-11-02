#ifndef HARDWARE_H
#define HARDWARE_H

#define MEM_SIZE (1 << 16)

// Opcodes

#define OP_NOP 0x0000
#define OP_MOV 0x1000
#define OP_LDR 0x2000
#define OP_STR 0x3000
#define OP_ADD 0x4000
#define OP_SUB 0x5000
#define OP_MUL 0x6000
#define OP_DIV 0x7000
#define OP_IOR 0x8000
#define OP_AND 0x9000
#define OP_XOR 0xA000
#define OP_SHR 0xB000
#define OP_SHL 0xC000
#define OP_ER1 0xD000
#define OP_ER2 0xE000
#define OP_HLT 0xF000

// Registers

#define REG_R0 0x0
#define REG_R1 0x1
#define REG_R2 0x2
#define REG_R3 0x3
#define REG_R4 0x4
#define REG_R5 0x5
#define REG_R6 0x6
#define REG_R7 0x7
#define REG_R8 0x8
#define REG_R9 0x9
#define REG_RA 0xA
#define REG_BP 0xB
#define REG_SP 0xC
#define REG_PC 0xD
#define REG_LR 0xE
#define REG_FL 0xF

// Flags

#define FL_CF        0b00001000
#define FL_OF        0b00000100
#define FL_SF        0b00000010
#define FL_ZF        0b00000001

#define TF_IMMEDIATE_ADDR 0b1000
#define TF_IMMEDIATE_VAL  0b0100
#define TF_BYTE           0b0010

#define MF_IMMEDIATE 0b10000000
#define MF_COND      0b01000000
#define MF_IS_SET    0b00100000
#define MF_CF        0b00001000
#define MF_OF        0b00000100
#define MF_SF        0b00000010
#define MF_ZF        0b00000001

#define AF_IMMEDIATE 0b1000
#define AF_UPDATE_FL 0b0100

// CPU states

#define CPU_RUNNING 0
#define CPU_HALTED 1
#define CPU_INVALID_INSN 2

// MMIO Registers

#define FB_OFFSET   0xF5A0
#define MMIO_OFFSET 0xFF00

#define REG_GPU_CTRL       0xFF00
#define REG_GPU_TILE_ROW   0xFF01
#define REG_GPU_TILE_COL   0xFF02
#define REG_GPU_TILE_COLOR 0xFF03
#define REG_GPU_TILE_CODE  0xFF05

#define REG_KBD_CTRL    0xFF44
#define REG_KBD_STATUS  0xFF45
#define REG_KBD_CODE    0xFF46

#define REG_INT_DEV_RET    0xFFEB
#define REG_INT_DEV_CTRL   0xFFED
#define REG_INT_DEV_CONF   0xFFEE
#define REG_INT_DEV_STATUS 0xFFEF
#define REG_INT_DEV_VEC_0  0xFFF0
#define REG_INT_DEV_VEC_1  0xFFF2
#define REG_INT_DEV_VEC_2  0xFFF4
#define REG_INT_DEV_VEC_3  0xFFF6
#define REG_INT_DEV_VEC_4  0xFFF8
#define REG_INT_DEV_VEC_5  0xFFFA
#define REG_INT_DEV_VEC_6  0xFFFC
#define REG_INT_DEV_VEC_7  0xFFFE

// MMIO Register flags

#define GPU_CTRL_ACCEL_MODE_ENABLE 0b00000100
#define GPU_CTRL_TRIGGER_ENABLE    0b00000010
#define GPU_CTRL_TRIGGER_ACTION    0b00000001

#define KBD_STATUS_PRESSED  0b00000001

#define INT_DEV_ENABLE  0b00000001

#define INT_DEV_0  0b00000001
#define INT_DEV_1  0b00000010
#define INT_DEV_2  0b00000100
#define INT_DEV_3  0b00001000
#define INT_DEV_4  0b00010000
#define INT_DEV_5  0b00100000
#define INT_DEV_6  0b01000000
#define INT_DEV_7  0b10000000



#endif

