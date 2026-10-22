#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "hardware.h"

typedef struct {
    char str[4];
    uint16_t op;
    int n_op;
} op_map_t;

typedef struct {
    char str[3];
    uint16_t reg;
} reg_map_t;

op_map_t op_maps[16] = {
    (op_map_t) {"NOP", NOP, 0},
    (op_map_t) {"MOV", MOV, 2},
    (op_map_t) {"LDI", LDI, 2},
    (op_map_t) {"LDR", LDR, 2},
    (op_map_t) {"STR", STR, 2},
    (op_map_t) {"JMP", JMP, 1},
    (op_map_t) {"JIS", JIS, 2},
    (op_map_t) {"CMP", CMP, 2},
    (op_map_t) {"ADD", ADD, 3},
    (op_map_t) {"SUB", SUB, 3},
    (op_map_t) {"AND", AND, 3},
    (op_map_t) {"IOR", IOR, 3},
    (op_map_t) {"XOR", XOR, 3},
    (op_map_t) {"SHR", SHR, 3},
    (op_map_t) {"SHL", SHL, 3},
    (op_map_t) {"HLT", HLT, 0},
};

reg_map_t reg_maps[16] = {
    (reg_map_t) {"R0", R0},
    (reg_map_t) {"R1", R1},
    (reg_map_t) {"R2", R2},
    (reg_map_t) {"R3", R3},
    (reg_map_t) {"R4", R4},
    (reg_map_t) {"R5", R5},
    (reg_map_t) {"R6", R6},
    (reg_map_t) {"R7", R7},
    (reg_map_t) {"R8", R8},
    (reg_map_t) {"R9", R9},
    (reg_map_t) {"RA", RA},
    (reg_map_t) {"BP", BP},
    (reg_map_t) {"SP", SP},
    (reg_map_t) {"PC", PC},
    (reg_map_t) {"IR", IR},
    (reg_map_t) {"FL", FL},
};




char** tokenize_insn(char* insn_str) {
    char **tokens;
    char token[8];
    int i = 0;
    int j = 0;

    memset(token, 0x00, 8);     

    tokens = calloc(4, sizeof(char*));

    if (!tokens)
        return NULL;

    for (int i = 0; i < 4; i++) {
        char *token = calloc(8, sizeof(char));

        if (!token)
            return NULL;
        
        tokens[i] = token;
    }


    for (int k = 0; k < strlen(insn_str); k++) {
        char c = insn_str[k];

        if (c == ' ') {
            memcpy(tokens[i++], token, strlen(token));
            memset(token, 0x00, 8);     
            j = 0;
        } else if (k == strlen(insn_str) - 1) {
            token[j++] = c; 
            memcpy(tokens[i++], token, strlen(token));
            memset(token, 0x00, 8);     
        } else {
            token[j++] = c; 
        }
    }

    return tokens;
}

int parse_hex(char* num_str, uint16_t* num_ptr) {
    uint16_t num = 0x0000;
    int str_len = strlen(num_str);

    if (num_str[str_len - 1] != 'H') 
        return 1;
    
    for (int i = str_len - 2, j = 0; i >= 0; i--, j++) {
        char c = num_str[i];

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

int parse_reg(char *str, uint16_t *reg_ptr) {
    if (strlen(str) != 2)
        return 1;

    for (int i = 0; i < 16; i++) {
        char *reg_str = reg_maps[i].str;

        if (str[0] == reg_str[0] && str[1] == reg_str[1]) {
            *reg_ptr = reg_maps[i].reg;
            return 0;
        }
    }

    return 1;
}

int parse_op(char *str, uint16_t *op_ptr) {
    if (strlen(str) != 3)
        return 1;

    for (int i = 0; i < 16; i++) {
        char *op_str = op_maps[i].str;


        if (str[0] == op_str[0] && str[1] == op_str[1] && str[2] == op_str[2]) {
            *op_ptr = op_maps[i].op;
            return 0;
        }
    }

    return 1;
}

int parse_insn(char **tokens, uint16_t *insn_ptr, uint16_t *val_ptr, int *has_val) 
{
    uint16_t insn = 0x0000;
    uint16_t op =   0x0000;
    uint16_t reg =  0x0000;
    uint16_t hex =  0x0000;
    int err;

    *has_val = 0;

    err = parse_op(tokens[0], &op);

    if (err)
        return err;

    insn |= op;

    switch (op) {
        case NOP:
        case HLT:
            break;
        case MOV:
        case LDR:
        case STR:
        case CMP:
            err = parse_reg(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_reg(tokens[2], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 4);

            break;
        case JIS:
            err = parse_reg(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_hex(tokens[2], &hex);

            if (err)
                return err;

            insn |= ((hex & 0x000F) << 4);

            break;
 
        case LDI:
            err = parse_reg(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_hex(tokens[2], &hex);

            if (err)
                return err;

            *has_val = 1;
            *val_ptr = hex;

            break;
        case JMP:
            err = parse_reg(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            break;
        case ADD:
        case SUB:
        case AND:
        case IOR:
        case XOR:
        case SHR:
        case SHL:
            err = parse_reg(tokens[1], &reg);

            // printf("INSN PARSING REG1 \"%s\" STATUS: %d\n", tokens[1], err);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_reg(tokens[2], &reg);

            // printf("INSN PARSING REG2 \"%s\" STATUS: %d\n", tokens[2], err);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 4);
            
            err = parse_reg(tokens[3], &reg);

            // printf("INSN PARSING REG3 \"%s\" STATUS: %d\n", tokens[3], err);

            if (err)
                return err;

            insn |= (reg & 0x000F);

            break;
        default:
            return 1;
    }
   
    *insn_ptr = insn;
    *val_ptr = hex;

    return 0;
}

char **load_file(char *path) {
    FILE *fptr;

    fptr = fopen(path, "r");

    if (!fptr)
        return NULL;

    char c;
    char insn_str[32];
    int i = 0;
    int j = 0;

    char **insn_text = calloc(256, sizeof(char*));

    if (!insn_text)
        return NULL;

    for (int i = 0; i < 256; i++) {
        char *insn_str = calloc(32, sizeof(char));
        
        if (!insn_str)
            return NULL;

        insn_text[i] = insn_str;
    }

    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n') {
            memcpy(insn_text[i++], insn_str, 32);
            memset(insn_str, 0x00, 32);    
            j = 0;
        } else {
            insn_str[j++] = c;
        }
    }

    fclose(fptr);
    
    return insn_text;
}

char* compile(char** insn_text) {
    int j = 0;
    char* code = calloc(512 * 2, sizeof(char));

    if (!code)
        return NULL;

    for (int i = 0; i < 256; i++) { 
        uint16_t insn;
        uint16_t val;
        int has_val;
        int err;

        printf("INSTRUCTION %3d: '%s'\n", i, insn_text[i]);
        printf("LENGTH: %d\n", strlen(insn_text[i]));

        if (strlen(insn_text[i]) < 2)
            return code;

        char **tokens = tokenize_insn(insn_text[i]);

        if (!tokens)
            return NULL;

        printf("PARTS: ");

        for (int i = 0; i < 4; i++)
            printf("'%s' ", tokens[i]);

        printf("\n");


        err = parse_insn(tokens, &insn, &val, &has_val);
        printf("STATUS: %d\n", err);

        if (err)
            return NULL;

        printf("PARSED: %04X", insn);

        code[j] = (insn >> 8);
        code[j + 1] = insn & 0x00FF;

        j += 2;

        if (has_val) {
            code[j] = (val >> 8);
            code[j + 1] = val & 0x00FF;

            printf(" %04X", val);

            j += 2;
        }

        printf("\n\n");

        for (int i = 0; i < 4; i++)
            free(tokens[i]);

        free(tokens);
    }

    return code;
}

int store_file(char *code, char *path) {
    FILE *fptr;

    fptr = fopen(path, "w");

    if (!fptr)
        return 1;

    fwrite(code, sizeof(char), 256, fptr); 

    fclose(fptr);
    
    return 0;
}

int main(int argc, char **argv) {
    char **insn_text;
    char *code;
    int err;

    if (argc < 3)
        return 1;

    insn_text = load_file(argv[1]);

    if (!insn_text)
        return 1;

    code = compile(insn_text);

    if (!code)
        return 1;

    err = store_file(code, argv[2]);

    if (err)
        return 1;

    for (int i = 0; i < 256; i++)
        free(insn_text[i]);

    free(insn_text);


    /*
    uint16_t op;

    printf("OP\nSTATUS: %d\n", parse_op("SHR", &op));
    printf("PARSED: %04X\n", op);

    uint16_t reg;

    printf("REG\nSTATUS: %d\n", parse_reg("BP", &reg));
    printf("PARSED: %04X\n", reg);
    */
    free(code);
 
    return 0;
}
