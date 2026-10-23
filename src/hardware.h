#ifndef HARDWARE_H
#define HARDWARE_H

#define MEM_SIZE (1 << 16)

#define NOP 0x0000
#define MOV 0x1000
#define LDI 0x2000
#define LDR 0x3000
#define STR 0x4000
#define JMP 0x5000
#define JIS 0x6000
#define CMP 0x7000
#define ADD 0x8000
#define SUB 0x9000
#define AND 0xA000
#define IOR 0xB000
#define XOR 0xC000
#define SHR 0xD000
#define SHL 0xE000
#define HLT 0xF000

#define R0 0x0
#define R1 0x1
#define R2 0x2
#define R3 0x3
#define R4 0x4
#define R5 0x5
#define R6 0x6
#define R7 0x7
#define R8 0x8
#define R9 0x9
#define RA 0xA
#define BP 0xB
#define SP 0xC
#define PC 0xD
#define IR 0xE
#define FL 0xF

#define BYTE 0x0001
#define WORD 0x0002

#define CF 0x8
#define OF 0x4
#define SF 0x2
#define ZF 0x1

// Display

#define BMP_ROM_OFFSET 0xE000
#define BMP_ROM_SIZE 0x2000
#define FB_SIZE 1200 


#endif

