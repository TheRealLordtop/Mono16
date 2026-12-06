#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "hardware.h"
#include "processor.h"
#include "memory.h"

uint16_t regs[16];

void cpu_dump() {
    for (int i = 0; i < 16; i++) {
        if (i >= REG_R0 && i <= REG_RA)
            printf("R%01X: %04X\n", i, regs[i]);

        if (i == REG_PC)
            printf("PC: %04X\n", regs[i]);

        if (i == REG_SP)
            printf("SP: %04X\n", regs[i]);

        if (i == REG_BP)
            printf("BP: %04X\n", regs[i]);
        
        if (i == REG_LR)
            printf("LR: %04X\n", regs[i]);

        if (i == REG_FL)
            printf("FL: %04X\n", regs[i]);
    }
}

void cpu_reset() 
{
    regs[REG_PC] = OFST_FW;
    printf("CPU: RESET\n");
}

int exec_on_flags(uint8_t fl) 
{
    uint8_t reg_fl = regs[REG_FL]; 

    if (!(fl & MF_COND))
        return 1;
    else if ((fl & MF_COND) && (fl & MF_IS_SET)) {
        if ((fl & MF_CF) && (reg_fl & MF_CF))
            return 1;
        else if ((fl & MF_OF) && (reg_fl & MF_OF))
            return 1;
        else if ((fl & MF_SF) && (reg_fl & MF_SF))
            return 1;
        else if ((fl & MF_ZF) && (reg_fl & MF_ZF))
            return 1;
        else
            return 0;

    } else if ((fl & MF_COND) && !(fl & MF_IS_SET)) {
        if ((fl & MF_CF) && !(reg_fl & MF_CF))
            return 1;
        else if ((fl & MF_OF) && !(reg_fl & MF_OF))
            return 1;
        else if ((fl & MF_SF) && !(reg_fl & MF_SF))
            return 1;
        else if ((fl & MF_ZF) && !(reg_fl & MF_ZF))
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

void cpu_run() 
{
    int cpu_status;
    uint32_t insn;
    uint16_t msw, lsw, op, val, addr;
    uint8_t  rx, ry, rz, fl;

    cpu_status = CPU_RUNNING;
 
    while (cpu_status == CPU_RUNNING) {
        insn  = (mem[regs[REG_PC] + 0] << 24);
        insn |= (mem[regs[REG_PC] + 1] << 16);
        insn |= (mem[regs[REG_PC] + 2] <<  8);
        insn |=  mem[regs[REG_PC] + 3];
     
        msw = ((insn & 0xFFFF0000) >> 16);
        lsw =  (insn & 0x0000FFFF);
        op =    msw & 0xF000;
     
        if (op == OP_MOV) {
            fl = (msw & 0x0FF0) >> 4;
            rx =  msw & 0x000F;
            ry =  lsw & 0x000F;
        } else if (op == OP_LDR || op == OP_STR) {
            fl = (msw & 0x0F00) >> 8;
            rx =  msw & 0x000F;
            ry =  lsw & 0x000F;
        } else if (op >= OP_ADD && op <= OP_SHL) {
            fl = (msw & 0x0F00) >> 8;
            rx = (msw & 0x00F0) >> 4;
            ry =  msw & 0x000F;
            rz =  lsw & 0x000F;
        }
     
        regs[REG_PC] += 4;
     
        switch (op) {
            case OP_NOP:
     
                break;
            case OP_MOV:
                if (fl & MF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[ry];
                }
     
                if (exec_on_flags(fl))
                    regs[rx] = val;
     
                break;
            case OP_LDR:
                if (fl & TF_IMMEDIATE_ADDR) {
                    addr = lsw;
                } else {
                    addr = regs[ry];
                }
     
                if (fl & TF_BYTE) {
                    regs[rx]  =  mem[addr];
                } else {
                    regs[rx]  = (mem[addr + 1] << 8);
                    regs[rx] |=  mem[addr];
                }
     
                break;
            case OP_STR:
                if (fl & TF_IMMEDIATE_ADDR) {
                    addr = lsw;
                } else {
                    addr = regs[ry];
                }
     
                if (fl & TF_IMMEDIATE_VAL) {
                    val = msw & 0x00FF;
                } else {
                    val = regs[rx];
                }
     
                if (fl & TF_BYTE) {
                    mem[addr] = val;
                } else {
                    mem[addr] = val;
                    mem[addr + 1] = (val >> 8);
                }
     
                break;
            case OP_ADD:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] + val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] + val, regs[ry], val);    
     
                break;
            case OP_SUB:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] - val;
     
                if (fl & AF_UPDATE_FL) {
                    update_flags((uint32_t) regs[ry] - val, regs[ry], val);    
                }
     
                break;
            case OP_MUL:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] * val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] * val, regs[ry], val);    
     
                break;
            case OP_DIV:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                if (!val) {
                    cpu_status = CPU_ERROR;
                    break;
                }
     
                regs[rx] = regs[ry] / val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] / val, regs[ry], val);    
     
                break;
            case OP_IOR:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] | val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] | val, regs[ry], val);    
     
                break;
            case OP_AND:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] & val;
     
                if (fl & AF_UPDATE_FL) {
                    update_flags((uint32_t) regs[ry] & val, regs[ry], val);    
                }
     
                break;
            case OP_XOR:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] ^ val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] ^ val, regs[ry], val);    
     
                break;
            case OP_SHR:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] >> val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] >> val, regs[ry], val);    
                
                break;
            case OP_SHL:
                if (fl & AF_IMMEDIATE) {
                    val = lsw;
                } else {
                    val = regs[rz];
                }
     
                regs[rx] = regs[ry] << val;
     
                if (fl & AF_UPDATE_FL)
                    update_flags((uint32_t) regs[ry] << val, regs[ry], val);    
     
                break;
            case OP_HLT:
                cpu_status = CPU_HALTED;
                printf("CPU: HALT AT %04X\n", mem[regs[REG_PC] - 4]);
     
                break;
            default:
                cpu_status = CPU_ERROR;
                printf("CPU: INVALID INSTRUCTION %08X AT %04X\n", insn, mem[regs[REG_PC]]);

                break;
            }

            usleep(10);
        }


}
