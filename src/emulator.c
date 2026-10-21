#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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
    uint8_t *mem = *mem_ptr;
    uint16_t *regs = *regs_ptr;

    while (1) {
        uint16_t pc   =  regs[PC];
        uint16_t insn = (mem[pc] << 8) | mem[pc + 1];
        uint16_t op  =   insn & 0xF000;
        uint8_t  dst =  (insn & 0x0F00) >> 8;
        uint8_t src_1 = (insn & 0x00F0) >> 4;
        uint8_t  src_2 = insn & 0x000F;
        uint8_t  val =   insn & 0x00FF;
        uint16_t adr =   insn & 0x0FFF;

        regs[PC] += 2;
        /*
        if (dst == 0x9 || dst == 0xD || dst == 0xE || dst == 0xF)
            return 1;

        if (src_1 == 0x9 || src_1  == 0xD || src_1 == 0xE || src_1 == 0xF)
            return 1;

        if (src_2 == 0x9 || src_2  == 0xD || src_2 == 0xE || src_2 == 0xF)
            return 1;
        */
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
            case JMP:
                regs[PC] = adr;

                break;
            case JIZ:
                if (regs[src_1] == 0)
                    regs[PC] = regs[dst];

                break;
            case ADD:
                if (dst >= R0 && dst <= R7)
                    regs[dst] = (regs[src_1] + regs[src_2]) & 0xFF;
                else
                    regs[dst] = regs[src_1] + regs[src_2];

                break;
            case XOR:
                regs[dst] = regs[src_1] ^ regs[src_2];

                break;
            case HLT:
                return 0;
            default:
                return 1;
        }
        usleep(100000);
        dump_mem(mem);
        dump_regs(regs);
    }

    *mem_ptr = mem;
    *regs_ptr = regs;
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

int main(int argc, char **argv) {
    uint8_t *mem;
    uint16_t *regs;
    int err;

    if (argc < 2)
        return 1;

    mem = calloc(MEM_SIZE, sizeof(uint8_t));
    regs = calloc(16, sizeof(uint16_t));

    if (!mem)
        return 1;

    if (!regs)
        return 1;

    err = load_prog(argv[1], mem);

    if (err)
        return err;

    err = run_cpu(&mem, &regs);

    if (err)
        return err;

    printf("\nREGISTER DUMP:\n");

    dump_regs(regs);

    printf("\nMEMORY DUMP:");

    dump_mem(mem);

    free(mem);
    free(regs);
    
    return 0;
}
