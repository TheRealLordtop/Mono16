#include <stdint.h>

#include "hardware.h"
#include "symtab.h"

symtab_t op_tab[] = {
    (symtab_t) {"NOP", OP_NOP},
    (symtab_t) {"MOV", OP_MOV},
    (symtab_t) {"LDR", OP_LDR},
    (symtab_t) {"STR", OP_STR},
    (symtab_t) {"ADD", OP_ADD},
    (symtab_t) {"SUB", OP_SUB},
    (symtab_t) {"MUL", OP_MUL},
    (symtab_t) {"DIV", OP_DIV},
    (symtab_t) {"IOR", OP_IOR},
    (symtab_t) {"AND", OP_AND},
    (symtab_t) {"XOR", OP_XOR},
    (symtab_t) {"SHR", OP_SHR},
    (symtab_t) {"SHL", OP_SHL},
    (symtab_t) {"HLT", OP_HLT},
};

symtab_t reg_tab[] = {
    (symtab_t) {"R0", REG_R0},
    (symtab_t) {"R1", REG_R1},
    (symtab_t) {"R2", REG_R2},
    (symtab_t) {"R3", REG_R3},
    (symtab_t) {"R4", REG_R4},
    (symtab_t) {"R5", REG_R5},
    (symtab_t) {"R6", REG_R6},
    (symtab_t) {"R7", REG_R7},
    (symtab_t) {"R8", REG_R8},
    (symtab_t) {"R9", REG_R9},
    (symtab_t) {"RA", REG_RA},
    (symtab_t) {"BP", REG_BP},
    (symtab_t) {"SP", REG_SP},
    (symtab_t) {"PC", REG_PC},
    (symtab_t) {"LR", REG_LR},
    (symtab_t) {"FL", REG_FL},
};

symtab_t mf_tab[] = {
    (symtab_t) {"?CF",  MF_COND | MF_CF | MF_IS_SET},
    (symtab_t) {"?NC",  MF_COND | MF_CF},
    (symtab_t) {"?OF",  MF_COND | MF_OF | MF_IS_SET},
    (symtab_t) {"?NO",  MF_COND | MF_OF},
    (symtab_t) {"?SF",  MF_COND | MF_SF | MF_IS_SET},
    (symtab_t) {"?NS",  MF_COND | MF_SF},
    (symtab_t) {"?ZF",  MF_COND | MF_ZF | MF_IS_SET},
    (symtab_t) {"?NZ",  MF_COND | MF_ZF},
};

symtab_t af_tab[] = {
    (symtab_t) {">FL",  AF_UPDATE_FL},
};


symtab_t tf_tab[] = {
    (symtab_t) {"WORD", TF_WORD},
    (symtab_t) {"BYTE", TF_BYTE},
};

symtab_t var_tab[VARS_SIZE] = {
    (symtab_t) {"OFST_MMIO",      OFST_MMIO},
    (symtab_t) {"OFST_FB",        OFST_FB},
    (symtab_t) {"OFST_BMP",       OFST_BMP},
    (symtab_t) {"OFST_SB",        OFST_SB},
    (symtab_t) {"OFST_FW",        OFST_FW},
    (symtab_t) {"REG_VDC_CTL",    REG_VDC_CTL},
    (symtab_t) {"REG_DSK_CMD",    REG_DSK_CMD},
    (symtab_t) {"REG_DSK_STA",    REG_DSK_STA},
    (symtab_t) {"REG_DSK_SEC",    REG_DSK_SEC},
    (symtab_t) {"REG_KBD_CTL",    REG_KBD_CTL},
    (symtab_t) {"REG_KBD_STA",    REG_KBD_STA},
    (symtab_t) {"REG_KBD_CODE",   REG_KBD_CODE},
    (symtab_t) {"REG_VDC_CTL",    REG_VDC_CTL},
    (symtab_t) {"VDC_CTL_MODE_PIXEL", VDC_CTL_MODE_PIXEL},
    (symtab_t) {"DSK_CMD_NONE",   DSK_CMD_NONE},
    (symtab_t) {"DSK_CMD_READ",   DSK_CMD_READ},
    (symtab_t) {"DSK_CMD_WRITE",  DSK_CMD_WRITE},
    (symtab_t) {"DSK_STA_READY",  DSK_STA_READY},
    (symtab_t) {"DSK_STA_BUSY",   DSK_STA_BUSY},
    (symtab_t) {"KBD_STA_PRESSED",KBD_STA_PRESSED},

    (symtab_t) {"VEC_TERM_RESET", VEC_TERM_RESET},
    (symtab_t) {"VEC_TERM_TOGGLE_CURSOR", VEC_TERM_SET_CURSOR},
    (symtab_t) {"VEC_TERM_SET_CURSOR", VEC_TERM_SET_CURSOR},
    (symtab_t) {"VEC_TERM_MOVE_CURSOR", VEC_TERM_MOVE_CURSOR},
    (symtab_t) {"VEC_TERM_NEW_LINE", VEC_TERM_NEW_LINE},
    (symtab_t) {"VEC_TERM_PUT_CHAR", VEC_TERM_PUT_CHAR},
    (symtab_t) {"VEC_TERM_PUT_STRING", VEC_TERM_PUT_STRING},
    (symtab_t) {"VEC_TERM_PUT_HEX", VEC_TERM_PUT_HEX},
    (symtab_t) {"VEC_INPUT_GET_KEY", VEC_INPUT_GET_KEY},

};
