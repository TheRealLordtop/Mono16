#include <stdio.h>

#define TOKENS_PER_LINE  6
#define KEYWORD_SIZE    32
#define LINE_SIZE (TOKENS_PER_LINE * KEYWORD_SIZE)

int get_line_count(FILE *fptr);

char** load_file(char *path, int *line_count_ptr);

int store_file(char *code, int code_size, char *path);

char** allocate_lines(int line_count);

void clean_lines(char **lines, int line_count);

char** tokenize_line(char* line);

void clean_tokens(char** tokens);
