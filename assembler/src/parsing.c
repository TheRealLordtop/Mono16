#include <math.h>
#include <stdint.h>
#include <stdlib.h>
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
        } else if (i == 0 && c == '-') {
            num = ~num + 1;
        } else {
            return 1;
        }
    }
    
    *num_ptr = num;

    return 0;
}

int parse_dec(char* str, uint16_t *num_ptr) 
{
    uint16_t num = 0x0000;
    int str_len = strlen(str);

    if (str_len > HEX_STR_LEN || str_len < 1)
        return 1;

    for (int i = str_len - 1, j = 0; i >= 0; i--, j++) {
        char c = str[i];

        if (c >= '0' && c <= '9') {
            num += (uint16_t) (pow(10.0, (double) j)) * (c - '0');
        } else if (i == 0 && c == '-') {
            num = ~num + 1;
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
        return 1;
    }

    *num_ptr = (uint16_t) str[1];

    return 0;
}

char* parse_string(char *str, int *data_size_ptr) 
{
    char *data;
    int str_len = strlen(str);

    data = calloc(str_len - 1, sizeof(char));

    if (!data) {
        printf("ERROR: COULD NOT ALLOCATE STRING\n");
        return NULL;
    }

    memcpy(data, str + 1, str_len - 2);

    *data_size_ptr = str_len - 1;

    return data;
}

int is_string(char *str) {
    int str_len = strlen(str);

    if (str_len > 64) {
        printf("ERROR: STRING IS TOO LARGE\n");
        return 0;
    }

    if (str[0] != '"' || str[str_len - 1] != '"')
        return 0;

    return 1;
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

int parse_reg(char *str, uint16_t *reg_ptr) 
{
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

int is_set_data(char *str)
{
    if (strcmp(str, "SET"))
        return 0;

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

int parse_def(char **tokens, uint16_t *num_ptr) 
{
    uint16_t num = 0x0000;

    if (strcmp(tokens[0], "DEF"))
        return 1;

    if (parse_hex(tokens[2], &num) && parse_dec(tokens[2], &num) && parse_char(tokens[2], &num))
        return 1;

    *num_ptr = num;

    return 0;
}

int parse_code_section(char **tokens, uint16_t *start_addr) 
{
    uint16_t num = 0x0000;

    if (strcmp(tokens[0], ".SECTION"))
        return 1;

    if (strcmp(tokens[1], "CODE"))
        return 1;

    if (parse_hex(tokens[2], &num))
        return 1;

    *start_addr = num;

    return 0;
}

int is_data_section(char **tokens) 
{
    if (strcmp(tokens[0], ".SECTION"))
        return 1;

    if (strcmp(tokens[1], "DATA"))
        return 1;

    return 0;
}

char* parse_set_data(char **tokens, int *data_size_ptr)
{
    uint16_t num;
    char *data;
    int data_size = -1;

    if (strcmp(tokens[0], "SET")) {
        printf("ERROR: INVALID FIRST TOKEN IN DATA SECTION\n");
        return NULL;
    }

    if (!strcmp(tokens[3], "BYTE")
        && (!parse_hex(tokens[2], &num)
        ||  !parse_dec(tokens[2], &num)
        ||  !resolve_var(tokens[2], &num)
        ||  !parse_char(tokens[2], &num))) {

        data_size = 1;
        data = calloc(data_size, sizeof(char));

        if (!data)
            return NULL;

        memcpy(data, &num, data_size);

    } else if (!strcmp(tokens[3], "WORD")
        && (!parse_hex(tokens[2], &num)
        ||  !parse_dec(tokens[2], &num)
        ||  !resolve_var(tokens[2], &num)
        ||  !parse_char(tokens[2], &num))) {

        data_size = 2;
        data = calloc(data_size, sizeof(char));

        if (!data)
            return NULL;

        memcpy(data, &num, data_size);

    } else if (!strcmp(tokens[3], "BLOCK") && !parse_dec(tokens[2], &num)) {

        data_size = num;
        data = calloc(data_size, sizeof(char));

        if (!data)
            return NULL;

    } else if (!strcmp(tokens[3], "STRING") && is_string(tokens[2])) {
        data = parse_string(tokens[2], &data_size);

        if (!data)
            return NULL;

    } else {
        printf("ERROR: PARSING DATA SECTION\n");
        return NULL;
    }

    *data_size_ptr = data_size;

    return data;
}

int parse_insn(char **tokens, uint32_t *insn_ptr) 
{
    uint32_t msw =   0x0000;
    uint32_t lsw =   0x0000;
    uint16_t op =    0x0000;
    uint16_t reg =   0x0000;
    uint16_t num =   0x0000;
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
            } else if (!parse_hex(tokens[2], &num) 
                    || !parse_dec(tokens[2], &num) 
                    || !resolve_var(tokens[2], &num) 
                    || !parse_char(tokens[2], &num)) {
                lsw |= num;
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
            } else if (!parse_hex(tokens[2], &num) 
                    || !parse_dec(tokens[2], &num) 
                    || !resolve_var(tokens[2], &num)) {
                lsw |= num;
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
            } else if (!parse_hex(tokens[1], &num) 
                    || !parse_dec(tokens[1], &num) 
                    || !resolve_var(tokens[1], &num)) {
                lsw |= num;
                flags |= TF_IMMEDIATE_ADDR;
            } else {
                return 1;
            }

            if (!parse_reg(tokens[2], &reg)) {
                msw |= reg;
            } else if (!parse_hex(tokens[2], &num) 
                    || !parse_dec(tokens[2], &num) 
                    || !resolve_var(tokens[2], &num) 
                    || !parse_char(tokens[2], &num)) {
                msw |= (num & 0xFF);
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
            } else if (!parse_hex(tokens[3], &num) 
                    || !parse_dec(tokens[3], &num) 
                    || !resolve_var(tokens[3], &num) 
                    || !parse_char(tokens[3], &num)) {
                lsw |= num;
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
