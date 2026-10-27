#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "cpu.h"
#include "hdw.h"
#include "mem.h"

uint8_t mem[MEM_SIZE] = {0};
uint16_t regs[16] = {0};

void dump_regs() {
    for (int i = 0; i < 16; i++) {
        if (i >= REG_R0 && i <= REG_RA)
            printf("R%01X: %04X\n", i, regs[i]);

        if (i == REG_PC)
            printf("PC: %04X\n", regs[i]);

        if (i == REG_SP)
            printf("SP: %04X\n", regs[i]);

        if (i == REG_BP)
            printf("BP: %04X\n", regs[i]);
        
        if (i == REG_IR)
            printf("IR: %04X\n", regs[i]);

        if (i == REG_FL)
            printf("FL: %04X\n", regs[i]);
    }
}

void dump_mem(int offset, int nbytes) {
    for (uint16_t i = offset; i < offset + nbytes; i++) {
        if ((i - offset) % 32 == 0)
            printf("\n%04X: ", i);

        printf("%02X ", mem[i]);
    }

    printf("\n");
}

int load_to_mem(uint8_t *mem, char *path, int offset) {
    FILE *fptr;
    char *data;
    long nread;
    long prog_size;

    fptr = fopen(path, "r");

    if (!fptr) {
        printf("CAN'T OPEN FILE\n");
        return 1;
    }

    fseek(fptr, 0L, SEEK_END);
    prog_size = ftell(fptr);

    if (prog_size > MEM_SIZE) {
        printf("PROGRAM SIZE EXCEEDS MEMORY SIZE");
        return 1;
    }

    rewind(fptr);

    data = calloc(prog_size, sizeof(char));
    
    if (!data)
        return 1;

    nread = fread(data, sizeof(char), prog_size, fptr); 

    if (nread != prog_size) {
        printf("FAILURE READING FILE: NOT ENOUGH BYTES\n");
        return 1;
    }

    memcpy(mem + offset, data, prog_size);

    free(data);

    fclose(fptr);
    
    return 0;
}

int exec_on_flags(uint8_t fl) 
{
    uint8_t reg_fl = regs[REG_FL]; 

    if (!(fl & FL_COND))
        return 1;
    else if ((fl & FL_COND) && (fl & FL_IS_SET)) {
        if ((fl & FL_CF) && (reg_fl & FL_CF))
            return 1;
        else if ((fl & FL_OF) && (reg_fl & FL_OF))
            return 1;
        else if ((fl & FL_SF) && (reg_fl & FL_SF))
            return 1;
        else if ((fl & FL_ZF) && (reg_fl & FL_ZF))
            return 1;
        else
            return 0;

    } else if ((fl & FL_COND) && !(fl & FL_IS_SET)) {
        if (!(fl & FL_CF) && !(reg_fl & FL_CF))
            return 1;
        else if (!(fl & FL_OF) && !(reg_fl & FL_OF))
            return 1;
        else if (!(fl & FL_SF) && !(reg_fl & FL_SF))
            return 1;
        else if (!(fl & FL_ZF) && !(reg_fl & FL_ZF))
            return 1;
        else 
            return 0;
    }

    return 1;
}

void update_flags(uint32_t res, uint16_t op1, uint16_t op2) 
{
    regs[REG_FL] = 0x0000;

    if (res >= 0x10000)
        regs[REG_FL] |= FL_CF;

    if (res >= 0x8000 && (op1 < 0x8000 || op2 < 0x8000))
        regs[REG_FL] |= FL_OF;

    if (res & 0x8000)
        regs[REG_FL] |= FL_SF;

    if (res == 0x0000)
        regs[REG_FL] |= FL_ZF;
}

void handle_int() {
    uint8_t dev_flag;
    uint8_t status = mem[REG_INT_DEV_STATUS];

    if (!status) 
        return;

    for (dev_flag = 0x80; dev_flag && !(status & dev_flag); dev_flag >>= 1);

    if (!(mem[REG_INT_DEV_CTRL]) || !(dev_flag & mem[REG_INT_DEV_CONF])) {
        mem[REG_INT_DEV_STATUS] = 0;
        return;
    }

    mem[REG_INT_DEV_STATUS] = 0;
    mem[REG_INT_DEV_CTRL] = 0;
    mem[REG_INT_DEV_RET] = regs[REG_PC];

    switch (dev_flag) {
        case INT_DEV_0:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_0];
            break;
        case INT_DEV_1:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_1];
            break;
        case INT_DEV_2:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_2];
            break;
        case INT_DEV_3:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_3];
            break;
        case INT_DEV_4:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_4];
            break;
        case INT_DEV_5:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_5];
            break;
        case INT_DEV_6:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_6];
            break;
        case INT_DEV_7:
            regs[REG_PC] = mem[REG_INT_DEV_VEC_7];
            break;
    } 
}

int run_cpu(int cpu_status) 
{
    uint32_t insn = 0x00000000;
    uint16_t msw, lsw, op;
    uint8_t  rx, ry, rz, fl;

    if (cpu_status == CPU_HALTED)
        return cpu_status;

    handle_int();

    insn |= (mem[regs[REG_PC] + 0] << 24);
    insn |= (mem[regs[REG_PC] + 1] << 16);
    insn |= (mem[regs[REG_PC] + 2] <<  8);
    insn |=  mem[regs[REG_PC] + 3];

    msw = ((insn & 0xFFFF0000) >> 16);
    lsw =  (insn & 0x0000FFFF);
    op =    msw & 0xF000;
    rx =   (msw & 0x0F00) >> 8;
    ry =   (msw & 0x00F0) >> 4;
    rz =    msw & 0x000F;
    fl =    lsw & 0x00FF;

    regs[REG_IR] = (insn >> 16);
    regs[REG_PC] += 4;

    switch (op) {
        case OP_NOP:
            if (fl & FL_UPDATE)
                cpu_status = CPU_INVALID_INSN;

            break;
        case OP_MOV:
            if (exec_on_flags(fl))
                regs[rx] = regs[ry];

            if (fl & FL_UPDATE)
                cpu_status = CPU_INVALID_INSN;

            break;
        case OP_LDI:
            fl = (ry << 4) | rz;

            if (exec_on_flags(fl))
                regs[rx] = lsw;

            if (fl & FL_UPDATE)
                cpu_status = CPU_INVALID_INSN;

            break;
        case OP_LDR:
            if (exec_on_flags(fl)) {
                if (!(fl & FL_BYTE)) {
                    regs[rx]  = (mem[regs[ry] + 1] << 8);
                    regs[rx] |=  mem[regs[ry]];
                } else {
                    regs[rx]  =  mem[regs[ry]];
                }
            }

            if (fl & FL_UPDATE)
                cpu_status = CPU_INVALID_INSN;

            break;
        case OP_STR:
            if (exec_on_flags(fl)) {
                if (!(fl & FL_BYTE))
                    mem[regs[rx] + 1] = (regs[ry] >> 8);

                mem[regs[rx]] = regs[ry];
            }

            if (fl & FL_UPDATE)
                cpu_status = CPU_INVALID_INSN;

            break;
        case OP_ADD:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] + regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] + regs[rz], regs[ry], regs[rz]);    
            }

            break;
        case OP_SUB:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] - regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] - regs[rz], regs[ry], regs[rz]);    
            }

            break;
        case OP_MUL:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] * regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] * regs[rz], regs[ry], regs[rz]);    
            }

            break;
        case OP_DIV:
            if (!regs[rz]) {
                cpu_status = CPU_INVALID_INSN;
                break;
            }

            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] / regs[rz];

                if (!regs[rz]) {
                    cpu_status = CPU_INVALID_INSN;
                    break;
                }

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] / regs[rz], regs[ry], regs[rz]);    
            }


            break;
        case OP_IOR:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] | regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] | regs[rz], regs[ry], regs[rz]);    
            }

            break;
        case OP_AND:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] & regs[rz];

                if (fl & FL_UPDATE) {
                    update_flags((uint32_t) regs[ry] & regs[rz], regs[ry], regs[rz]);    
                }
            }

            break;
        case OP_XOR:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] ^ regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] ^ regs[rz], regs[ry], regs[rz]);    
            }

            break;
        case OP_SHR:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] >> regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] >> regs[rz], regs[ry], regs[rz]);    
            }
            
            break;
        case OP_SHL:
            if (exec_on_flags(fl)) {
                regs[rx] = regs[ry] << regs[rz];

                if (fl & FL_UPDATE)
                    update_flags((uint32_t) regs[ry] << regs[rz], regs[ry], regs[rz]);    
            }
            break;
        case OP_ERR:
            if (exec_on_flags(fl))
                cpu_status = CPU_INVALID_INSN;

            break;
        case OP_HLT:
            if (exec_on_flags(fl))
                cpu_status = CPU_HALTED;

            break;
        default:
            cpu_status = CPU_INVALID_INSN;

            break;
    }

    // dump_regs();

    return cpu_status;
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
