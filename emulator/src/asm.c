#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "hdw.h"

#define TOKENS_PER_LINE  6
#define KEYWORD_SIZE    16
#define REG_STR_LEN      2
#define OP_STR_LEN       3
#define FLAG_STR_LEN     3
#define SIZE_STR_LEN     4
#define HEX_STR_LEN      5

#define LINE_SIZE (TOKENS_PER_LINE * KEYWORD_SIZE)

typedef struct {
    char keyword[KEYWORD_SIZE];
    uint16_t code;
} keycode_map_t;

keycode_map_t op_maps[16] = {
    (keycode_map_t) {"NOP", OP_NOP},
    (keycode_map_t) {"MOV", OP_MOV},
    (keycode_map_t) {"LDR", OP_LDR},
    (keycode_map_t) {"STR", OP_STR},
    (keycode_map_t) {"ADD", OP_ADD},
    (keycode_map_t) {"SUB", OP_SUB},
    (keycode_map_t) {"MUL", OP_MUL},
    (keycode_map_t) {"DIV", OP_DIV},
    (keycode_map_t) {"IOR", OP_IOR},
    (keycode_map_t) {"AND", OP_AND},
    (keycode_map_t) {"XOR", OP_XOR},
    (keycode_map_t) {"SHR", OP_SHR},
    (keycode_map_t) {"SHL", OP_SHL},
    (keycode_map_t) {"HLT", OP_HLT},
};

keycode_map_t reg_maps[16] = {
    (keycode_map_t) {"R0", REG_R0},
    (keycode_map_t) {"R1", REG_R1},
    (keycode_map_t) {"R2", REG_R2},
    (keycode_map_t) {"R3", REG_R3},
    (keycode_map_t) {"R4", REG_R4},
    (keycode_map_t) {"R5", REG_R5},
    (keycode_map_t) {"R6", REG_R6},
    (keycode_map_t) {"R7", REG_R7},
    (keycode_map_t) {"R8", REG_R8},
    (keycode_map_t) {"R9", REG_R9},
    (keycode_map_t) {"RA", REG_RA},
    (keycode_map_t) {"BP", REG_BP},
    (keycode_map_t) {"SP", REG_SP},
    (keycode_map_t) {"PC", REG_PC},
    (keycode_map_t) {"LR", REG_LR},
    (keycode_map_t) {"FL", REG_FL},
};

keycode_map_t mf_maps[8] = {
    (keycode_map_t) {"?CF",  MF_COND | MF_CF | MF_IS_SET},
    (keycode_map_t) {"?NC",  MF_COND | MF_CF},
    (keycode_map_t) {"?OF",  MF_COND | MF_OF | MF_IS_SET},
    (keycode_map_t) {"?NO",  MF_COND | MF_OF},
    (keycode_map_t) {"?SF",  MF_COND | MF_SF | MF_IS_SET},
    (keycode_map_t) {"?NS",  MF_COND | MF_SF},
    (keycode_map_t) {"?ZF",  MF_COND | MF_ZF | MF_IS_SET},
    (keycode_map_t) {"?NZ",  MF_COND | MF_ZF},
};

keycode_map_t af_maps[1] = {
    (keycode_map_t) {">FL",  AF_UPDATE_FL},
};


keycode_map_t tf_maps[2] = {
    (keycode_map_t) {"WORD", 0x00},
    (keycode_map_t) {"BYTE", TF_BYTE},
};

keycode_map_t var_maps[256];
int var_i = 0;

int parse_hex(char* str, uint16_t* num_ptr) {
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

int is_op(char *str) {
    if (strlen(str) != OP_STR_LEN)
        return 0;

    for (int i = 0; i < 16; i++) {
        char *op_str = op_maps[i].keyword;

        if (!strcmp(str, op_str)) {
            return 1;
        }
    }

    return 0;
}

int parse_op(char *str, uint16_t *op_ptr) {
    if (strlen(str) != OP_STR_LEN)
        return 1;

    for (int i = 0; i < 16; i++) {
        char *op_str = op_maps[i].keyword;

        if (!strcmp(str, op_str)) {

            *op_ptr = op_maps[i].code;
            return 0;
        }
    }

    return 1;
}

int parse_reg(char *str, uint16_t *reg_ptr) {
    if (strlen(str) != REG_STR_LEN)
        return 1;

    for (int i = 0; i < 16; i++) {
        char *reg_str = reg_maps[i].keyword;

        if (!strcmp(str, reg_str)) {
            *reg_ptr = reg_maps[i].code;

            return 0;
        }
    }

    return 1;
}

int parse_flags(char *str, keycode_map_t *maps, int map_size, uint8_t *flags_ptr) {
    if (strlen(str) < FLAG_STR_LEN || strlen(str) > SIZE_STR_LEN)
        return 1;

    for (int i = 0; i < map_size; i++) {
        char *flags_str = maps[i].keyword;

        if (strlen(str) == strlen(flags_str) && !strcmp(str, flags_str)) {
            *flags_ptr |= maps[i].code;

            return 0;
        }
    }

    return 1;
}

int resolve_var(char *str, uint16_t* val_ptr) {
    if (str[0] != '_' || str[1] != '_')
        return 1;

    str += 2;

    for (int i = 0; i < 256; i++) {
        char *var_str = var_maps[i].keyword;

        if (strlen(str) == strlen(var_str) && !strcmp(str, var_str)) {
            *val_ptr = var_maps[i].code;

            return 0;
        }
    }

    printf("UNDEFINED VARIABLE '%s'\n", str);

    return 1;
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
            } else {
                return 1;
            }

            if (parse_flags(tokens[3], mf_maps, 9, &flags) && strlen(tokens[3])) {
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
            } else {
                return 1;
            }

            if (!parse_flags(tokens[3], tf_maps, 2, &flags)) {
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
            } else {
                return 1;
            }

            if (!parse_reg(tokens[2], &reg)) {
                msw |= reg;
            } else if (!parse_hex(tokens[2], &hex)) {
                msw |= (hex & 0xFF);
                flags |= TF_IMMEDIATE_VAL;
            } else {
                return 1;
            }

            if (!parse_flags(tokens[3], tf_maps, 2, &flags)) {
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
            } else {
                return 1;
            }

            if (parse_flags(tokens[4], af_maps, 1, &flags) && strlen(tokens[4])) {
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
    char line[LINE_SIZE];
    int c;
    int line_count = 0;
    int i = 0;
    int j = 0;

    line_count = get_line_count(fptr);
    lines = calloc(line_count, sizeof(char*));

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
            strncpy(lines[i++], line, LINE_SIZE);
            line[LINE_SIZE - 1] = '\0';
            memset(line, '\0', LINE_SIZE);    
            j = 0;
        } else {
            line[j++] = c;
        }
    }

    memset(line, '\0', LINE_SIZE);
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

    memset(token, '\0', KEYWORD_SIZE);     

    tokens = calloc(TOKENS_PER_LINE, sizeof(char*));

    if (!tokens)
        return NULL;

    for (int i = 0; i < TOKENS_PER_LINE; i++) {
        char *token = calloc(KEYWORD_SIZE, sizeof(char));

        if (!token)
            return NULL;
        
        tokens[i] = token;
    }

    for (int k = 0; k < strlen(line) && i < TOKENS_PER_LINE && j < KEYWORD_SIZE; k++) {
        char c = line[k];

        if (c == ' ') {
            strncpy(tokens[i++], token, KEYWORD_SIZE - 1);
            memset(token, '\0', KEYWORD_SIZE);     
            j = 0;
        } else if (k == strlen(line) - 1) {
            token[j++] = c; 
            strncpy(tokens[i++], token, KEYWORD_SIZE - 1);
            memset(token, '\0', KEYWORD_SIZE);     
        } else {
            token[j++] = c; 
        }
    }

    if (j == KEYWORD_SIZE) {
        printf("KEYWORD LENGTH OUT OF BOUNDS\n");
        return NULL;
    }

    return tokens;
}

int set_var(char *str, uint16_t val) 
{
    if (strlen(str) < 4 || str[0] != '_' || str[1] != '_' || str[strlen(str) - 1] != ':') {
        printf("INVALID SYNTAX '%s'\n", str);
        return 1;
    }

    str[strlen(str) - 1] = '\0';
    str += 2;

    for (int i = 0; i < var_i; i++) {
        if (!strcmp(str, var_maps[i].keyword)) {
            printf("VARIABLE '%s' HAS BEEN ALREADY SET TO '%04X'\n", str, var_maps[i].code);
            return 1;
        }
    }

    strncpy(var_maps[var_i].keyword, str, KEYWORD_SIZE - 1);
    var_maps[var_i].code = val; 

    if (var_i < 63)
        var_i++;
    else {
        printf("NO MORE SPACE VAR VARIABLES\n");
        return 1;
    }

    printf("VARIABLE '%s' HAS BEEN SUCCESSFULLY SET TO '%04X'\n", str, val);

    return 0;
}

int preprocess(char **lines, int line_count, uint16_t addr) 
{
    int err = 0;
    int var_i = 0;
    // uint16_t addr = 0;

    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        char **tokens;

        if (line[0] == ';' || line[0] == '\0')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return 1;

        if (!is_op(tokens[0])) {
            err = set_var(tokens[0], addr);
            line[0] = ';';
        } else {
            addr += 4;
        }

        if (err) {
            printf("ERROR: COULD NOT SET VARIABLE '%s'\n", tokens[0]);
            return 1;
        }

        // printf("LINE: %s\n", line);

        for (int i = 0; i < TOKENS_PER_LINE; i++)
            free(tokens[i]);

        free(tokens);
    }

    printf("\n");

    return 0;
}

char* assemble(char **lines, int line_count, int *code_size_ptr) {
    int j = 0;
    int code_size = 0;
    char* code = NULL; 
    char* code_goal = NULL;

    code_size = line_count * 8;
    code = calloc(code_size, sizeof(char));

    if (!code)
        return NULL;
        
    uint16_t addr = 0;

    for (int i = 0; i < line_count; i++) { 
        char **tokens;
        uint32_t insn;
        int err;

        if (lines[i][0] == ';' || lines[i][0] == '\0')
            continue;

        printf("LINE    %2.0d: %s\n", i + 1, lines[i]);

        tokens = tokenize_line(lines[i]);

        if (!tokens) {
            printf("ERROR: TOKENIZING LINE");
            return NULL;
        }

        err = parse_insn(tokens, &insn);

        if (err) {
            printf("ERROR: PARSING INSTRUCTION\n");
            return NULL;
        }

        printf("ADDR: %04X: %04X\n\n", addr, insn);

        code[j + 0] = (insn >> 24);
        code[j + 1] = (insn >> 16);
        code[j + 2] = (insn >>  8);
        code[j + 3] = (insn);

        j += 4;
        addr += 4;

        for (int i = 0; i < TOKENS_PER_LINE; i++)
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
    uint16_t offset;
    int line_count;
    int code_size;
    int err;

    if (argc < 4) {
        printf("ERROR: NOT ENOUGH ARGUMENTS\n");
        return 1;
    }

    lines = load_file(argv[1], &line_count);

    if (!lines) {
        printf("ERROR: LOADING SOURCE CODE\n");
        return 1;
    }

    err = parse_hex(argv[3], &offset);

    if (err) {
        printf("ERROR: UNDEFINED OFFSET\n");
        return 1;
    }

    err = preprocess(lines, line_count, offset);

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
