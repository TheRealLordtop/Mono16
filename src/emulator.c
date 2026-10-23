#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "emulator.h"
#include "hardware.h"

uint8_t mem[MEM_SIZE] = {0};
uint16_t regs[16];

void dump_regs() {
    for (int i = 0; i < 16; i++) {
        if (i >= R0 && i <= RA)
            printf("R%01X: %04X\n", i, regs[i]);

        if (i == PC)
            printf("PC: %04X\n", regs[i]);

        if (i == SP)
            printf("SP: %04X\n", regs[i]);

        if (i == BP)
            printf("BP: %04X\n", regs[i]);
        
        if (i == IR)
            printf("IR: %04X\n", regs[i]);
 
    }
}

void dump_mem() {
    for (uint16_t pc = 0; pc < 128; pc += 2) {
        uint16_t insn = (mem[pc] << 8) | mem[pc + 1];

        if (pc % 12 == 0)
            printf("\n");

        printf("%03X: %04X | ", pc, insn);
    }

    printf("\n");
}

int load_to_mem(uint8_t *mem, char *path, int offset, int nbytes) {
    FILE *fptr;
    char *data;
    long nread;

    fptr = fopen(path, "r");

    if (!fptr) {
        printf("CAN'T OPEN FILE\n");
        return 1;
    }

    data = calloc(nbytes, sizeof(char));
    
    if (!data)
        return 1;

    nread = fread(data, sizeof(char), nbytes, fptr); 

    if (nread != nbytes) {
        printf("NOT ENOUGH BYTES\n");
        return 1;
    }

    memcpy(mem + offset, data, nbytes);

    free(data);

    fclose(fptr);
    
    return 0;
}

int run_cpu() {
    int cpu_stop = 0;
    uint16_t insn = (mem[regs[PC]] << 8) | mem[regs[PC] + 1];
    uint16_t val;
    uint16_t op =    insn & 0xF000;
    uint8_t  rx =   (insn & 0x0F00) >> 8;
    uint8_t  ry =   (insn & 0x00F0) >> 4;
    uint8_t  rz =    insn & 0x000F;

    regs[IR] = insn;
        
    printf("INSTRUCTION: %04X\n", insn);

    regs[PC] += 2;

    switch (op) {
        case NOP:

            break;
        case MOV:
            regs[rx] = regs[ry];

            break;
        case LDI:
            val = (mem[regs[PC]] << 8) | mem[regs[PC] + 1];
            regs[rx] = val;
            regs[PC] += 2;

            break;
        case LDR:
            if (rz == WORD) {
                regs[rx]  = mem[regs[ry]];
                regs[rx] |= (mem[regs[ry] + 1] << 8);
            } else if (rz == BYTE) {
                regs[rx]  = mem[regs[ry]];
            } else {
                cpu_stop = 1;
            }

            break;
        case STR:
            if (rz == WORD) {
                mem[regs[rx]] = regs[ry];
                mem[regs[rx] + 1] = (regs[ry] >> 8);
            } else if (rz == BYTE) {
                regs[rx] = mem[regs[ry]];
            } else {
                cpu_stop = 1;
            }


            mem[regs[rx]] = regs[ry];

            break;
        case JMP:
            regs[PC] = regs[rx];

            break;
        case JIS:
            if (regs[FL] & rz)
                regs[PC] = regs[rx];

            break;
        case CMP:
            uint32_t res = regs[rx] - regs[ry];

            if (!res)
                regs[FL] |= ZF;

            if (res & 0x1000)
                regs[FL] |= SF;

            break;
        case ADD:
            regs[rx] = regs[ry] + regs[rz];

            break;
        case SUB:
            regs[rx] = regs[ry] + (~regs[rz] + 1);

            break;
        case AND:
            regs[rx] = regs[ry] & regs[rz];

            break;
        case IOR:
            regs[rx] = regs[ry] | regs[rz];

            break;
        case XOR:
            regs[rx] = regs[ry] ^ regs[rz];

            break;
        case SHR:
            regs[rx] = regs[ry] >> regs[rz];
            
            break;
        case SHL:
            regs[rx] = regs[ry] << regs[rz];

            break;
        case HLT:
            cpu_stop = 1;

            break;
        default:
            cpu_stop = 1;

            break;
    }

    printf("\nMEMORY DUMP:\n");

    dump_mem();
    
    printf("\nREGISTER DUMP:\n");

    dump_regs();

    return cpu_stop;
}

int load_prog(char *path, int nbytes) {
    FILE *fptr;
    char *code;
    long nread;

    fptr = fopen(path, "r");

    if (!fptr)
        return 1;

    code = calloc(nbytes, sizeof(char));
    
    if (!code)
        return 1;

    nread = fread(code, sizeof(char), nbytes, fptr); 

    if (!nread)
        return 1;

    memcpy(mem, code, nbytes);

    free(code);

    fclose(fptr);
    
    return 0;

}
