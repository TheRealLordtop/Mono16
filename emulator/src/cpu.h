#ifndef CPU_H
#define CPU_H

#include <stdint.h>

#include "mem.h"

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
#define CPU_HALTED  1
#define CPU_ERROR   2

extern uint8_t mem[MEM_SIZE];
extern uint16_t regs[16];

void power_on();

void cpu_dump();

void cpu_reset();

void cpu_run();

#endif
