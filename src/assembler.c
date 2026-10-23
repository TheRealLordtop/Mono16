#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "hardware.h"

#define INSN_SIZE     2
#define LINE_SIZE    32
#define KEYWORD_SIZE  8
#define REG_STR_LEN   2
#define OP_STR_LEN    3
#define MACRO_STR_LEN 5

typedef struct {
    char keyword[KEYWORD_SIZE];
    uint16_t code;
} keycode_map_t;

keycode_map_t op_maps[16] = {
    (keycode_map_t) {"NOP", NOP},
    (keycode_map_t) {"MOV", MOV},
    (keycode_map_t) {"LDI", LDI},
    (keycode_map_t) {"LDR", LDR},
    (keycode_map_t) {"STR", STR},
    (keycode_map_t) {"JMP", JMP},
    (keycode_map_t) {"JIS", JIS},
    (keycode_map_t) {"CMP", CMP},
    (keycode_map_t) {"ADD", ADD},
    (keycode_map_t) {"SUB", SUB},
    (keycode_map_t) {"AND", AND},
    (keycode_map_t) {"IOR", IOR},
    (keycode_map_t) {"XOR", XOR},
    (keycode_map_t) {"SHR", SHR},
    (keycode_map_t) {"SHL", SHL},
    (keycode_map_t) {"HLT", HLT},
};

keycode_map_t reg_maps[16] = {
    (keycode_map_t) {"R0", R0},
    (keycode_map_t) {"R1", R1},
    (keycode_map_t) {"R2", R2},
    (keycode_map_t) {"R3", R3},
    (keycode_map_t) {"R4", R4},
    (keycode_map_t) {"R5", R5},
    (keycode_map_t) {"R6", R6},
    (keycode_map_t) {"R7", R7},
    (keycode_map_t) {"R8", R8},
    (keycode_map_t) {"R9", R9},
    (keycode_map_t) {"RA", RA},
    (keycode_map_t) {"BP", BP},
    (keycode_map_t) {"SP", SP},
    (keycode_map_t) {"PC", PC},
    (keycode_map_t) {"IR", IR},
    (keycode_map_t) {"FL", FL},
};

keycode_map_t macro_maps[6] = {
    (keycode_map_t) {"_WORD", WORD},
    (keycode_map_t) {"_BYTE", BYTE},
    (keycode_map_t) {"_CF", CF},
    (keycode_map_t) {"_OF", OF},
    (keycode_map_t) {"_SF", SF},
    (keycode_map_t) {"_ZF", ZF},
};

keycode_map_t var_maps[256];
int var_i = 0;

int parse_hex(char* num_str, uint16_t* num_ptr) {
    uint16_t num = 0x0000;
    int str_len = strlen(num_str);

    if (str_len > 5 || str_len < 2)
        return 1;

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

int parse_op(char *str, uint16_t *op_ptr) {
    for (int i = 0; i < 16; i++) {
        char *op_str = op_maps[i].keyword;

        if (str[0] == op_str[0] && str[1] == op_str[1] && str[2] == op_str[2]) {
            *op_ptr = op_maps[i].code;
            return 0;
        }
    }

    return 1;
}

int parse_reg(char *str, uint16_t *reg_ptr) {
    for (int i = 0; i < 16; i++) {
        char *reg_str = reg_maps[i].keyword;

        if (str[0] == reg_str[0] && str[1] == reg_str[1]) {
            *reg_ptr = reg_maps[i].code;
            return 0;
        }
    }

    return 1;
}

int parse_macro(char *str, uint16_t *macro_ptr) {
    for (int i = 0; i < 6; i++) {
        char *macro_str = macro_maps[i].keyword;

        if (strlen(str) == strlen(macro_str) && !strcmp(str, macro_str)) {
            *macro_ptr = macro_maps[i].code;
            return 0;
        }
    }

    return 1;
}

int resolve_var(char *str, uint16_t* val_ptr) {
    if (str[0] != '_' || str[1] != '_')
        return 1;

    str += 2;

    for (int i = 0; i < 64; i++) {
        char *var_str = var_maps[i].keyword;

        if (strlen(str) == strlen(var_str) && !strcmp(str, var_str)) {
            *val_ptr = var_maps[i].code;

            return 0;
        }
    }

    return 1;
}

int parse_keyword(char *str, uint16_t *code_ptr) {
    uint16_t code;

    if (strlen(str) >= KEYWORD_SIZE || strlen(str) < 2)
        return 1;

    if (strlen(str) == OP_STR_LEN && str[0] != '_')
        return parse_op(str, code_ptr);
    
    if (strlen(str) == REG_STR_LEN && str[0] != '_')
        return parse_reg(str, code_ptr);
    
    if (str[0] == '_' && str[1] != '_')
        return parse_macro(str, code_ptr);

    return 1;
}

int parse_insn(char **tokens, uint16_t *insn_ptr, uint16_t *val_ptr, int *has_val) 
{
    uint16_t insn = 0x0000;
    uint16_t op =   0x0000;
    uint16_t reg =  0x0000;
    uint16_t hex =  0x0000;
    uint16_t macro = 0x0000;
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
        case CMP:
            err = parse_keyword(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_keyword(tokens[2], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 4);

            break;
        case LDR:
        case STR:
            err = parse_keyword(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_keyword(tokens[2], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 4);

            err = parse_keyword(tokens[3], &macro);

            if (err)
                return err;

            insn |= (macro & 0x000F);

            break;
 
        case JIS:
            err = parse_keyword(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_keyword(tokens[2], &macro);

            if (err)
                return err;

            insn |= (macro & 0x000F);

            break;
        case LDI:
            err = parse_keyword(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = resolve_var(tokens[2], &hex);

            if (!err) {
                *has_val = 1;
                *val_ptr = hex;

                break;
            }
                
            err = parse_hex(tokens[2], &hex);

            if (err)
                return err;

            *has_val = 1;
            *val_ptr = hex;

            break;
        case JMP:
            err = parse_keyword(tokens[1], &reg);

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
            err = parse_keyword(tokens[1], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 8);

            err = parse_keyword(tokens[2], &reg);

            if (err)
                return err;

            insn |= ((reg & 0x000F) << 4);
            
            err = parse_keyword(tokens[3], &reg);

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

int get_line_count(FILE *fptr) {
    int count = 0;
    int c;

    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n')
            count++;
    } 

    rewind(fptr);

    return count;
}

char** load_file(char *path, int *line_count_ptr) {
    FILE *fptr;

    fptr = fopen(path, "r");

    if (!fptr)
        return NULL;

    char **lines;
    char c;
    char line[LINE_SIZE];
    int line_count = 0;
    int i = 0;
    int j = 0;

    line_count = get_line_count(fptr);
    lines = calloc(line_count + 100, sizeof(char*));

    if (!lines)
        return NULL;

    for (int i = 0; i < line_count; i++) {
        char *line = calloc(LINE_SIZE, sizeof(char));
        
        if (!line)
            return NULL;

        lines[i] = line;
    }

    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n') {
            memcpy(lines[i++], line, LINE_SIZE);
            memset(line, 0x00, LINE_SIZE);    
            j = 0;
        } else {
            line[j++] = c;
        }
    }

    memset(line, 0x00, LINE_SIZE);
    *line_count_ptr = line_count;

    fclose(fptr);
    
    return lines;
}

char** tokenize_line(char* line) {
    char **tokens;
    char token[KEYWORD_SIZE];
    int i = 0;
    int j = 0;

    if (strlen(line) >= LINE_SIZE)
        return NULL;

    memset(token, 0x00, KEYWORD_SIZE);     

    tokens = calloc(4, sizeof(char*));

    if (!tokens)
        return NULL;

    for (int i = 0; i < 4; i++) {
        char *token = calloc(KEYWORD_SIZE, sizeof(char));

        if (!token)
            return NULL;
        
        tokens[i] = token;
    }


    for (int k = 0; k < strlen(line); k++) {
        char c = line[k];

        // if (k >= KEYWORD_SIZE)

        if (c == ' ') {
            memcpy(tokens[i++], token, KEYWORD_SIZE);
            memset(token, 0x00, KEYWORD_SIZE);     
            j = 0;
        } else if (k == strlen(line) - 1) {
            token[j++] = c; 
            memcpy(tokens[i++], token, KEYWORD_SIZE);
            memset(token, 0x00, KEYWORD_SIZE);     
        } else {
            token[j++] = c; 
        }
    }

    return tokens;
}

int set_var(char *str, uint16_t val) 
{
    if (strlen(str) < 4 || str[0] != '_' || str[1] != '_' || str[strlen(str) - 1] != ':')
        return 1;

    str[strlen(str) - 1] = '\0';
    str += 2;

    memcpy(var_maps[var_i].keyword, str, strlen(str));
    var_maps[var_i].code = val; 

    if (var_i < 63)
        var_i++;
    else 
        return 1;

    printf("VARIABLE '%s' IS SET TO '%04X'\n\n", str, val);

    return 0;
}

int preprocess(char **lines, int line_count) 
{
    int err = 0;
    int var_i = 0;
    uint16_t addr = 0;

    for (int i = 0; i < line_count; i++) {
        uint16_t op;
        char *line = lines[i];
        char **tokens;

        if (line[0] == ';' || line[0] == '\0')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return 1;

        err = parse_op(tokens[0], &op);

        if (!err && op == LDI) {
            addr += 4;
            continue;
        } else if (!err) {
            addr += 2;
            continue;
        }

        err = set_var(tokens[0], addr);

        if (err)
            return 1;

        line[0] = ';';

        //for (int i = 1; i < LINE_SIZE - 2; i++)
        //    line[i] = ' ';

        for (int i = 0; i < 4; i++)
            free(tokens[i]);

        free(tokens);
    }

    return 0;
}

char* assemble(char **lines, int line_count, int *code_size_ptr) {
    int j = 0;
    int code_size = 0;
    char* code = NULL; 
    char* code_goal = NULL;

    code_size = line_count * 4;
    code = calloc(code_size, sizeof(char));

    if (!code)
        return NULL;

    for (int i = 0; i < line_count; i++) { 
        char **tokens;
        uint16_t insn;
        uint16_t val;
        int has_val;
        int err;

        printf("LINE: %3d: '%s'\n", i, lines[i]);

        if (lines[i][0] == ';' || lines[i][0] == '\0')
            continue;

        tokens = tokenize_line(lines[i]);

        if (!tokens) {
            printf("ERROR: TOKENIZING LINE");
            return NULL;
        }

        err = parse_insn(tokens, &insn, &val, &has_val);

        if (err) {
            printf("ERROR: PARSING INSTRUCTION\n");
            return NULL;
        }

        printf("CODE:      %04X", insn);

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

    code_goal = realloc(code, j);

    if (!code_goal)
        return NULL;

    *code_size_ptr = j;

    return code;
}

int store_file(char *code, int code_size, char *path) {
    FILE *fptr;
    long written;

    fptr = fopen(path, "w");

    if (!fptr)
        return 1;

    written = fwrite(code, sizeof(char), code_size, fptr); 

    if (written != code_size)
        return 1;

    fclose(fptr);
    
    return 0;
}

int main(int argc, char **argv) {
    char **lines;
    char *code;
    int line_count;
    int code_size;
    int err;

    if (argc < 3) {
        printf("ERROR: NOT ENOUGH ARGUMENTS\n");
        return 1;
    }

    lines = load_file(argv[1], &line_count);

    if (!lines) {
        printf("ERROR: LOADING SOURCE CODE\n");
        return 1;
    }

    err = preprocess(lines, line_count);

    if (err) {
        printf("ERROR: PREPROCESSING\n");
        return 1;
    }

    code = assemble(lines, line_count, &code_size);

    if (!code) {
        printf("ERROR: ASSEMBLING\n");
        return 1;
    }

    err = store_file(code, code_size, argv[2]);

    if (err) {
        printf("ERROR: WRITING BINARY INTO THE FILE\n");
        return 1;
    }

    for (int i = 0; i < line_count; i++)
        free(lines[i]);

    free(lines);
    free(code);
 
    return 0;
}
