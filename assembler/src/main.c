#include <stdlib.h>
#include <stdio.h>

#include "assembling.h"
#include "text_processing.h"

int main(int argc, char **argv) {
    char **lines;
    char *binary;
    int line_count;
    int binary_size;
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

    binary = assemble(lines, line_count, &binary_size);

    if (!binary) {
        printf("ERROR: ASSEMBLING\n");
        return 1;
    }

    err = store_file(binary, binary_size, argv[2]);

    if (err) {
        printf("ERROR: WRITING BINARY INTO THE FILE\n");
        return 1;
    }

    printf("BINARY WRITTEN INTO THE FILE\n");

    clean_lines(lines, line_count);
    free(binary);
 
    return 0;
}
