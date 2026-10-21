#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "emulator.h"
#include "hardware.h"

void dump_regs(uint16_t *regs) {
    for (int i = 0; i < 16; i++) {
        if (i >= R0 && i <= R7)
            printf("R%01X: %02X\n", i, regs[i]);

        if (i == PC)
            printf("PC: %04X\n", regs[i]);

        if (i == SP)
            printf("SP: %04X\n", regs[i]);

        if (i == BP)
            printf("BP: %04X\n", regs[i]);
        
        if (i == AR)
            printf("AR: %04X\n", regs[i]);
 
    }
}

void dump_mem(uint8_t *mem) {
    for (uint16_t pc = 0; pc < (MEM_SIZE >> 7); pc += 2) {
        uint16_t insn = (mem[pc] << 8) | mem[pc + 1];

        if (pc % 12 == 0)
            printf("\n");

        printf("%03X: %04X | ", pc, insn);
    }

    printf("\n");
}

int run_cpu(uint8_t **mem_ptr, uint16_t **regs_ptr) {
    int cpu_stop = 0;

    uint8_t *mem = *mem_ptr;
    uint16_t *regs = *regs_ptr;

    uint16_t pc   =  regs[PC];
    uint16_t insn = (mem[pc] << 8) | mem[pc + 1];
    uint16_t op  =   insn & 0xF000;
    uint8_t  dst =  (insn & 0x0F00) >> 8;
    uint8_t src_1 = (insn & 0x00F0) >> 4;
    uint8_t  src_2 = insn & 0x000F;
    uint8_t  val =   insn & 0x00FF;
    uint16_t adr =   insn & 0x0FFF;

    regs[PC] += 2;

    switch (op) {
        case NOP:

            break;
        case MOV:
            regs[dst] = regs[src_1];

            break;
        case LDR:
            regs[dst] = mem[regs[src_1]];

            break;
        case LDI:
            regs[dst] = val;

            break;
        case LDA:
            regs[AR] = adr;

            break;
        case STR:
            mem[regs[dst]] = regs[src_1];

            break;
        case JMP:
            regs[PC] = adr;

            break;
        case JIZ:
            if (regs[src_1] == 0)
                regs[PC] = regs[dst];

            break;
        case ADD:
            if (dst >= R0 && dst <= R7)
                regs[dst] = (regs[src_1] + regs[src_2]) & 0x00FF;
            else
                regs[dst] = regs[src_1] + regs[src_2];

            break;
        case SUB:
            if (dst >= R0 && dst <= R7)
                regs[dst] = (regs[src_1] + (~regs[src_2] + 1)) & 0x00FF;
            else
                regs[dst] = regs[src_1] + (~regs[src_2] + 1);

            break;
        case AND:
            regs[dst] = regs[src_1] & regs[src_2];

            break;
        case IOR:
            regs[dst] = regs[src_1] | regs[src_2];

            break;
        case XOR:
            regs[dst] = regs[src_1] ^ regs[src_2];

            break;
        case SHR:
            regs[dst] = (regs[src_1] >> regs[src_2]) & 0x00FF;
            
            break;
        case SHL:
            regs[dst] = (regs[src_1] << regs[src_2]) & 0x00FF;

            break;
        case HLT:
            cpu_stop = 1;

            break;
        default:
            cpu_stop = 1;

            break;
    }

    printf("\nMEMORY DUMP:\n");

    dump_mem(mem);
    
    printf("\nREGISTER DUMP:\n");

    dump_regs(regs);

    *mem_ptr = mem;
    *regs_ptr = regs;

    usleep(125000);

    return cpu_stop;
}

int load_prog(char *path, uint8_t *mem) {
    FILE *fptr;
    char *code;
    long nread;

    fptr = fopen(path, "r");

    if (!fptr)
        return 1;

    code = calloc(256, sizeof(char));
    
    if (!code)
        return 1;

    nread = fread(code, sizeof(char), 256, fptr); 

    if (!nread)
        return 1;

    memcpy(mem, code, 256);

    free(code);

    fclose(fptr);
    
    return 0;

}
