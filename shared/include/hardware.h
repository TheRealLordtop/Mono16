#ifndef HARDWARE_H
#define HARDWARE_H

// CPU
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
#define TF_WORD           0b0000

#define MF_IMMEDIATE 0b10000000
#define MF_COND      0b01000000
#define MF_IS_SET    0b00100000
#define MF_CF        0b00001000
#define MF_OF        0b00000100
#define MF_SF        0b00000010
#define MF_ZF        0b00000001

#define AF_IMMEDIATE 0b1000
#define AF_UPDATE_FL 0b0100

// MEMORY
#define OFST_MMIO           0xE000
#define OFST_FB             0xED00
#define OFST_BMP            0xF500
#define OFST_SB             0xFD00
#define OFST_FW             0xFF00

#define KRNL_VEC_FS_MFS (OFST_KRNL_VEC + 2)

// VIDEO
#define REG_VDC_CTL 0xE000

#define VDC_CTL_ENABLE_TRIGGER 0x01
#define VDC_CTL_MODE_PIXEL     0x02

// KEYBOARD
#define REG_KBD_CTL  0xE020
#define REG_KBD_STA  0xE021
#define REG_KBD_CODE 0xE022

#define KBD_STA_PRESSED     0x01

// DISK
#define DSK_SEC_SIZE 512

#define REG_DSK_CMD 0xE010
#define REG_DSK_STA 0xE011
#define REG_DSK_SEC 0xE012

#define DSK_STA_READY 0x00
#define DSK_STA_BUSY  0x01

#define DSK_CMD_NONE  0x00
#define DSK_CMD_READ  0x01
#define DSK_CMD_WRITE 0x02

// KERNEL VECTORS
#define VEC_TERM_RESET          0x0000
#define VEC_TERM_TOGGLE_CURSOR  0x0002
#define VEC_TERM_SET_CURSOR     0x0004
#define VEC_TERM_MOVE_CURSOR    0x0006
#define VEC_TERM_NEW_LINE       0x0008
#define VEC_TERM_PUT_CHAR       0x000A
#define VEC_TERM_PUT_STRING     0x000C
#define VEC_TERM_PUT_HEX        0x000E
#define VEC_INPUT_GET_KEY       0x0010

#endif

