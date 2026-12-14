#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "text_processing.h"

int get_line_count(FILE *fptr) 
{
    int count = 0;
    int c;

    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n')
            count++;
    } 

    rewind(fptr);

    return count;
}

char** load_file(char *path, int *line_count_ptr) 
{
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
    lines = allocate_lines(line_count);

    memset(line, '\0', LINE_SIZE);    

    while ((c = fgetc(fptr)) != EOF) {
        //printf("CHAR: %c, %d\n", c, c);
        if (c == '\n') {
            strncpy(lines[i++], line, LINE_SIZE);
            line[LINE_SIZE - 1] = '\0';
            //printf("LINE: '%s'\n\n", line);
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

int store_file(char *code, int code_size, char *path) 
{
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

char** allocate_lines(int line_count)
{
    char **lines = calloc(line_count, sizeof(char*));

    if (!lines)
        return NULL;

    for (int i = 0; i < line_count; i++) {
        char *line = calloc(LINE_SIZE, sizeof(char));
        
        if (!line)
            return NULL;

        lines[i] = line;
    }

    return lines;
}

void clean_lines(char **lines, int line_count) {
    for (int i = 0; i < line_count; i++)
        free(lines[i]);

    free(lines);
}

char** tokenize_line(char* line) 
{
    char **tokens;
    char token[KEYWORD_SIZE];
    int is_literal = 0;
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

        if ((c == '"' || c == '\'') && !is_literal)
            is_literal = 1; 
        else if ((c == '"' || c == '\'') && is_literal)
            is_literal = 0; 

        if (c == ' ' && !is_literal) {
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

void clean_tokens(char** tokens) {
    for (int i = 0; i < TOKENS_PER_LINE; i++)
        free(tokens[i]);

    free(tokens);
}
