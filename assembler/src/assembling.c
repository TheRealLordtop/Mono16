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

int get_data_line_count(char **lines, int line_count)
{
    int count = 0;
    char **tokens;

    for (int i = 0; i < line_count; i++) {
        tokens = tokenize_line(lines[i]);

        if (!tokens)
            return 0;

        if (is_set_data(tokens[0]))
            count++;

        clean_tokens(tokens);
    } 

    return count;
}

char** extract_data_lines(char **lines, int line_count, int *data_line_count_ptr)
{
    int err = 0;
    char **data_lines;
    char line[LINE_SIZE];
    int data_line_count = 0;
    int data_start = -1;
    int j = 0;

    data_line_count = get_data_line_count(lines, line_count);
    data_lines = allocate_lines(data_line_count);

    if (!data_lines)
        return NULL;

    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        char **tokens;

        if (line[0] == ';')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return NULL;

        if (!is_data_section(tokens)) {
            data_start = i;
            clean_tokens(tokens);

            break;
        }

        clean_tokens(tokens);
    }

    if (data_start == -1) {
        printf("ERROR: COULD NOT FIND DATA SECTION\n");
        return NULL;
    }

    for (int i = data_start + 1; i < line_count; i++) {
        char *line = lines[i];
        char **tokens;

        if (line[0] == ';' || line[0] == '\0')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return NULL;

        if (is_set_data(tokens[0])) {
            data_lines[j++] = line;
            printf("DATA LINE %d: '%s'\n", i, line);
        } else {
            printf("ERROR: DATA SECTION EXTRACTION LINE %d: '%s'\n", i, line);
            return NULL;
        }

        clean_tokens(tokens);
    }

    *data_line_count_ptr = data_line_count;

    return data_lines;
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

        if (line[0] == ';' || line[0] == '\0')
            continue;

        tokens = tokenize_line(line);

        if (!tokens)
            return NULL;

        if (!parse_code_section(tokens, &code_addr)) {
            code_start = i + 1;
            clean_tokens(tokens);

            break;
        } else if (!parse_def(tokens, &hex)) {
            err = set_var(tokens[1], hex);

            if (err) {
                printf("ERROR: COULD NOT SET MACRO '%s' AT LINE %d\n", tokens[0], i + 1);
                return NULL;
            }

        } else {
            printf("ERROR: INVALID TOKEN '%s' AT LINE %d\n", tokens[0], i + 1);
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

            if (err) {
                printf("ERROR: COULD NOT SET LABEL '%s' AT LINE %d\n", tokens[0], i + 1);
                return NULL;
            }
        } else if (is_op(tokens[0])) {
            code_lines[j++] = line;
            addr += 4;
        } else if (!is_data_section(tokens)) {
            printf("CODE SECTION EXTRACTED\n");
            clean_tokens(tokens);

            break;
        } else {
            printf("ERROR: INVALID TOKEN '%s' AT LINE %d\n", tokens[0], i + 1);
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

    code_size = line_count * 4;
    code = calloc(code_size, sizeof(char));

    if (!code)
        return NULL;
        
    uint16_t addr = offset;

    printf("\n");

    for (int i = 0; i < line_count; i++) { 
        char **tokens;
        uint32_t insn;
        int err;


        tokens = tokenize_line(lines[i]);

        if (!tokens) {
            printf("ERROR: TOKENIZING LINE");
            return NULL;
        }

        err = parse_insn(tokens, &insn);


        if (err) {
            printf("%04X  --------  %s\n", addr, lines[i]);
            printf("ERROR: PARSING INSTRUCTION\n");
            return NULL;
        }

        printf("%04X  %08X  %s\n", addr, insn, lines[i]);

        code[j + 0] = (insn >> 24);
        code[j + 1] = (insn >> 16);
        code[j + 2] = (insn >>  8);
        code[j + 3] = (insn);

        j += 4;
        addr += 4;

        clean_tokens(tokens);
    }

    printf("\n");

    *code_size_ptr = j;

    return code;
}


char* generate_data(char **data_lines, int data_line_count, int *data_size_ptr, uint16_t offset) 
{
    int err = 0;
    int data_i = 0;
    char *data;

    data = calloc(256, sizeof(char));

    if (!data) {
        printf("ERROR: ALLOCATING DATA SEGMENT\n");
        return NULL;
    }

    for (int i = 0; i < data_line_count; i++) {
        char **tokens;
        char *data_chunk;
        int data_chunk_size;

        tokens = tokenize_line(data_lines[i]);

        if (!tokens) {
            printf("ERROR: TOKENIZING LINE\n");
            return NULL;
        }

        data_chunk = parse_set_data(tokens, &data_chunk_size);

        if (!data_chunk) {
            printf("ERROR: PARSE SET DATA\n");
            return NULL;
        }

        memcpy(data + data_i, data_chunk, data_chunk_size);
        free(data_chunk);

        if (set_var(tokens[1], offset + data_i)) {
            printf("ERROR: SETTING VARIABLE DATA\n");
            return NULL;
        }

        data_i += data_chunk_size;
        clean_tokens(tokens);
    }

    set_var("HEAP_PTR", offset + data_i);

    if (data_i & 1)
        data_i++;

    *data_size_ptr = data_i;

    return data;
}

char* assemble(char **lines, int line_count, int *binary_size_ptr) {
    char **code_lines;
    char **data_lines;
    char *code;
    char *data;
    char *binary;
    uint16_t code_addr;
    int code_line_count;
    int data_line_count;
    int code_size;
    int data_size;

    code_lines = extract_code_lines(lines, line_count, &code_line_count, &code_addr);

    if (!code_lines) {
        printf("ERROR: CODE COULD NOT BE EXTRACTED\n");
        return NULL;
    }

    data_lines = extract_data_lines(lines, line_count, &data_line_count);

    if (!data_lines) {
        printf("ERROR: DATA COULD NOT BE EXTRACTED\n");
        return NULL;
    }

    data = generate_data(data_lines, data_line_count, &data_size, code_addr + code_line_count * 4);

    if (!data) {
        printf("ERROR: GENERATING DATA\n");
        return NULL;
    }

    code = generate_code(code_lines, code_line_count, &code_size, code_addr);

    if (!code) {
        printf("ERROR: GENERATING CODE\n");
        return NULL;
    }

    binary = calloc(code_size + data_size, sizeof(char));

    if (!binary) {
        printf("ERROR: COULD NOT ALLOCATE BINARY");
        return NULL;
    }

    memcpy(binary, code, code_size);
    memcpy(binary + code_size, data, data_size);

    free(code);
    free(data);

    *binary_size_ptr = code_size + data_size;

    printf("BINARY ASSEMBLED\n");

    return binary;
}
