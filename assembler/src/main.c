#include <stdlib.h>
#include <stdio.h>

#include "assembling.h"
#include "text_processing.h"

int main(int argc, char **argv) {
    char **lines;
    char **code_lines;
    char *code;
    uint16_t code_addr;
    int line_count;
    int code_line_count;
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

    code_lines = extract_code_lines(lines, line_count, &code_line_count, &code_addr);

    if (!code_lines) {
        printf("ERROR: CODE COULD NOT BE EXTRACTED\n");
        return 1;
    }

    code = generate_code(code_lines, code_line_count, &code_size, code_addr);

    if (!code) {
        printf("ERROR: ASSEMBLING\n");
        return 1;
    }

    err = store_file(code, code_size, argv[2]);

    if (err) {
        printf("ERROR: WRITING BINARY INTO THE FILE\n");
        return 1;
    }

    clean_lines(lines, line_count);
    free(code);
 
    return 0;
}
