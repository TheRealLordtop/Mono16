#include <stdint.h>
#include <string.h>

#include "hardware.h"
#include "parsing.h"
#include "symtab.h"

int parse_hex(char* str, uint16_t *num_ptr) 
{
    uint16_t num = 0x0000;
    int str_len = strlen(str);

    if (str_len > HEX_STR_LEN || str_len < 2)
        return 1;

    if (str[str_len - 1] != 'H')
        return 1;
    
    for (int i = str_len - 2, j = 0; i >= 0; i--, j++) {
        char c = str[i];

        if (c >= '0' && c <= '9') {
            num += (1 << 4 * j) * (c - '0');
        } else if (c >= 'A' && c <= 'F') {
            num += (1 << 4 * j) * (c - 'A' + 10);
        } else {
            return 1;
        }
    }
    
    *num_ptr = num;

    return 0;
}

int parse_char(char *str, uint16_t *num_ptr) 
{
    uint16_t num = 0x0000;
    int str_len = strlen(str);

    if (str[0] != '\'' || str_len != 3 || str[2] != '\'') {
        printf("FUCK\n");
        return 1;
    }

    *num_ptr = (uint16_t) str[1];

    return 0;
}

int is_op(char *str) 
{
    if (strlen(str) != OP_STR_LEN)
        return 0;

    for (int i = 0; i < sizeof(op_tab) / sizeof(op_tab[0]); i++) {
        char *op_str = op_tab[i].keyword;

        if (!strcmp(str, op_str)) {
            return 1;
        }
    }

    return 0;
}

int parse_op(char *str, uint16_t *op_ptr) 
{
    if (strlen(str) != OP_STR_LEN)
        return 1;

    for (int i = 0; i < sizeof(op_tab) / sizeof(op_tab[0]); i++) {
        char *op_str = op_tab[i].keyword;

        if (!strcmp(str, op_str)) {

            *op_ptr = op_tab[i].code;
            return 0;
        }
    }

    return 1;
}

int parse_reg(char *str, uint16_t *reg_ptr) {
    if (strlen(str) != REG_STR_LEN)
        return 1;

    for (int i = 0; i < sizeof(reg_tab) / sizeof(reg_tab[0]); i++) {
        char *reg_str = reg_tab[i].keyword;

        if (!strcmp(str, reg_str)) {
            *reg_ptr = reg_tab[i].code;

            return 0;
        }
    }

    return 1;
}

int parse_flags(char *str, symtab_t *tab, int tab_size, uint8_t *flags_ptr) 
{
    if (strlen(str) < FLAG_STR_LEN || strlen(str) > SIZE_STR_LEN)
        return 1;

    for (int i = 0; i < tab_size; i++) {
        char *flags_str = tab[i].keyword;

        if (strlen(str) == strlen(flags_str) && !strcmp(str, flags_str)) {
            *flags_ptr |= tab[i].code;

            return 0;
        }
    }

    return 1;
}

int resolve_var(char *str, uint16_t* val_ptr) 
{
    for (int i = 0; i < VARS_SIZE; i++) {
        char *var_str = var_tab[i].keyword;

        if (strlen(str) == strlen(var_str) && !strcmp(str, var_str)) {
            *val_ptr = var_tab[i].code;

            return 0;
        }
    }

    return 1;
}

int parse_label(char **tokens) 
{
    char *str = tokens[0];

    if (str[strlen(str) - 1] != ':')
        return 1;

    str[strlen(str) - 1] = '\0';

    return 0;
}

int parse_def(char **tokens, uint16_t *hex_ptr) 
{
    uint16_t hex = 0x0000;

    if (strcmp(tokens[0], "DEF"))
        return 1;

    if (parse_hex(tokens[2], &hex))
        return 1;

    *hex_ptr = hex;

    return 0;
}

int parse_code_section(char **tokens, uint16_t *start_addr) 
{
    uint16_t hex = 0x0000;

    if (strcmp(tokens[0], ".SECTION"))
        return 1;

    if (strcmp(tokens[1], "CODE"))
        return 1;

    if (parse_hex(tokens[2], &hex))
        return 1;

    *start_addr = hex;

    return 0;
}

int parse_insn(char **tokens, uint32_t *insn_ptr) 
{
    uint32_t msw =   0x0000;
    uint32_t lsw =   0x0000;
    uint16_t op =    0x0000;
    uint16_t reg =   0x0000;
    uint16_t hex =   0x0000;
    uint8_t flags =  0x00;
    int err = 1;

    err = parse_op(tokens[0], &op);

    if (err)
        return err;

    msw |= op;

    switch (op) {
        case OP_NOP:
        case OP_HLT:

            break;
        case OP_MOV:
            if (!parse_reg(tokens[1], &reg)) {
                msw |= reg;
            } else {
                return 1;
            }

            if (!parse_reg(tokens[2], &reg)) {
                lsw |= reg;
            } else if (!parse_hex(tokens[2], &hex)) {
                lsw |= hex;
                flags |= MF_IMMEDIATE;
            } else if (!resolve_var(tokens[2], &hex)) {
                lsw |= hex;
                flags |= MF_IMMEDIATE;
            } else if (!parse_char(tokens[2], &hex)) {
                lsw |= hex;
                flags |= MF_IMMEDIATE;
            } else {
                return 1;
            }

            if (parse_flags(tokens[3], mf_tab, sizeof(mf_tab) / sizeof(mf_tab[0]), &flags) && strlen(tokens[3])) {
                return 1;
            }

            msw |= (flags << 4);

            break;
        case OP_LDR:
            if (!parse_reg(tokens[1], &reg)) {
                msw |= reg;
            } else {
                return 1;
            }

            if (!parse_reg(tokens[2], &reg)) {
                lsw |= reg;
            } else if (!parse_hex(tokens[2], &hex)) {
                lsw |= hex;
                flags |= TF_IMMEDIATE_ADDR;
            } else if (!resolve_var(tokens[2], &hex)) {
                lsw |= hex;
                flags |= TF_IMMEDIATE_ADDR;
            } else {
                return 1;
            }

            if (!parse_flags(tokens[3], tf_tab, sizeof(tf_tab) / sizeof(tf_tab[0]), &flags)) {
                msw |= (flags << 8);
            } else {
                return 1;
            }

            break;
        case OP_STR:
            if (!parse_reg(tokens[1], &reg)) {
                lsw |= reg;
            } else if (!parse_hex(tokens[1], &hex)) {
                lsw |= hex;
                flags |= TF_IMMEDIATE_ADDR;
            } else if (!resolve_var(tokens[1], &hex)) {
                lsw |= hex;
                flags |= TF_IMMEDIATE_ADDR;
            } else {
                return 1;
            }

            if (!parse_reg(tokens[2], &reg)) {
                msw |= reg;
            } else if (!parse_hex(tokens[2], &hex)) {
                msw |= (hex & 0xFF);
                flags |= TF_IMMEDIATE_VAL;
            } else if (!resolve_var(tokens[2], &hex)) {
                msw |= (hex & 0xFF);
                flags |= TF_IMMEDIATE_VAL;
            } else if (!parse_char(tokens[2], &hex)) {
                msw |= (hex & 0xFF);
                flags |= TF_IMMEDIATE_VAL;
            } else {
                return 1;
            }

            if (!parse_flags(tokens[3], tf_tab, sizeof(tf_tab) / sizeof(tf_tab[0]), &flags)) {
                msw |= (flags << 8);
            } else {
                return 1;
            }

            break;
        case OP_ADD:
        case OP_SUB:
        case OP_MUL:
        case OP_DIV:
        case OP_IOR:
        case OP_AND:
        case OP_XOR:
        case OP_SHR:
        case OP_SHL:
            if (!parse_reg(tokens[1], &reg)) {
                msw |= (reg << 4);
            } else {
                return 1;
            }

            if (!parse_reg(tokens[2], &reg)) {
                msw |= reg;
            } else {
                return 1;
            }

            if (!parse_reg(tokens[3], &reg)) {
                lsw |= reg;
            } else if (!parse_hex(tokens[3], &hex)) {
                lsw |= hex;
                flags |= AF_IMMEDIATE;
            } else if (!resolve_var(tokens[3], &hex)) {
                lsw |= hex;
                flags |= AF_IMMEDIATE;
            } else if (!parse_char(tokens[3], &hex)) {
                lsw |= hex;
                flags |= AF_IMMEDIATE;
            } else {
                return 1;
            }

            if (parse_flags(tokens[4], af_tab, sizeof(af_tab) / sizeof(af_tab[0]), &flags) && strlen(tokens[4])) {
                return 1;
            }

            msw |= (flags << 8);

            break;
        default:
            return 1;
    }
   
    *insn_ptr = (msw << 16) | lsw;

    return 0;
}
