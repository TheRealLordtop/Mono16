#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "hardware.h"
#include "assembling.h"
#include "parsing.h"
#include "symtab.h"

int var_i = 22;

int set_var(char *str, uint16_t val) 
{
    if (strlen(str) < 2) {
        printf("INVALID SYNTAX '%s'\n", str);
        return 1;
    }

    for (int i = 0; i < var_i; i++) {
        if (!strcmp(str, var_tab[i].keyword)) {
            printf("VARIABLE '%s' HAS BEEN ALREADY SET TO '%04X'\n", str, var_tab[i].code);
            return 1;
        }
    }

    strncpy(var_tab[var_i].keyword, str, KEYWORD_SIZE - 1);
    var_tab[var_i].code = val; 

    if (var_i < VARS_SIZE - 1) {
        var_i++;
    } else {
        printf("NO MORE SPACE VAR VARIABLES\n");
        return 1;
    }

    printf("VARIABLE '%s' HAS BEEN SUCCESSFULLY SET TO '%04X'\n", str, val);

    return 0;
}

int get_code_line_count(char **lines, int line_count) 
{
    int count = 0;
    char **tokens;

    for (int i = 0; i < line_count; i++) {
        tokens = tokenize_line(lines[i]);

        if (!tokens)
            return 0;

        if (is_op(tokens[0]))
            count++;

        clean_tokens(tokens);
    } 

    return count;
}

char** extract_code_lines(char **lines, int line_count, int *code_line_count_ptr, uint16_t *code_addr_ptr) 
{
    int err = 0;
    char **code_lines;
    char line[LINE_SIZE];
    int code_line_count = 0;
    int code_start = -1;
    int j = 0;
    uint16_t code_addr = 0x0000;
    uint16_t addr = 0x0000;
    uint16_t hex = 0x0000;

    code_line_count = get_code_line_count(lines, line_count);
    code_lines = allocate_lines(code_line_count);

    if (!code_lines)
        return NULL;

    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        char **tokens;

        if (line[0] == ';')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return NULL;

        if (line[0] == '.' && !parse_code_section(tokens, &code_addr)) {
            code_start = i;
            clean_tokens(tokens);

            break;
        } else if (!parse_def(tokens, &hex)) {
            err = set_var(tokens[1], hex);
        } else if (is_op(tokens[0])) {
            printf("ERROR: LINE %d INSTRUCTION BEFORE CODE SECTION\n", i + 1);
            return NULL;
        }

        if (err) {
            printf("ERROR: COULD NOT SET MACRO '%s'\n", tokens[0]);
            return NULL;
        }

        clean_tokens(tokens);
    }

    if (code_start == -1) {
        printf("ERROR: COULD NOT FIND CODE SECTION\n");
        return NULL;
    }

    addr = code_addr;

    for (int i = code_start; i < line_count; i++) {
        char *line = lines[i];
        char **tokens;

        if (line[0] == ';' || line[0] == '\0')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return NULL;

        if (!parse_label(tokens)) {
            err = set_var(tokens[0], addr);
        } else if (is_op(tokens[0])) {
            code_lines[j++] = line;
            addr += 4;
            printf("CODE LINE %d: '%s'\n", i, line);
        }

        if (err) {
            printf("ERROR: COULD NOT SET LABEL '%s'\n", tokens[0]);
            return NULL;
        }

        clean_tokens(tokens);
    }

    *code_line_count_ptr = code_line_count;
    *code_addr_ptr = code_addr;

    return code_lines;
}

char* generate_code(char **lines, int line_count, int *code_size_ptr, uint16_t offset) 
{
    int j = 0;
    int code_size = 0;
    char* code = NULL; 
    char* code_goal = NULL;

    code_size = line_count * 8;
    code = calloc(code_size, sizeof(char));

    if (!code)
        return NULL;
        
    uint16_t addr = offset;

    for (int i = 0; i < line_count; i++) { 
        char **tokens;
        uint32_t insn;
        int err;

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

        clean_tokens(tokens);
    }

    code_goal = realloc(code, j);

    if (!code_goal) {
        printf("ERROR: REALLOCATION\n");
        return NULL;
    }

    *code_size_ptr = j;

    return code;
}


