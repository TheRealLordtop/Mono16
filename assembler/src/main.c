#include <stdlib.h>
#include <stdio.h>

#include "assembling.h"
#include "debug.h"
#include "parsing.h"
#include "text_processing.h"

int main(int argc, char **argv) {
    char **lines;
    char *binary;
    int line_count;
    uint16_t code_addr;
    int binary_size;
    int err;

    if (argc < 4) {
        ERROR_PRINT("ERROR: NOT ENOUGH ARGUMENTS\n");
        return 1;
    }

    if (parse_hex(argv[3], &code_addr)) {
        ERROR_PRINT("ERROR: INVALID CODE START ADDRESS '%s'\n", argv[3]);
        return 1;
    } 

    lines = load_file(argv[1], &line_count);

    if (!lines) {
        ERROR_PRINT("ERROR: LOADING SOURCE CODE '%s'\n", argv[1]);
        return 1;
    }
    
    binary = assemble(lines, line_count, code_addr, &binary_size);

    if (!binary) {
        ERROR_PRINT("ERROR: ASSEMBLING '%s'\n", argv[1]);
        return 1;
    }

    err = store_file(binary, binary_size, argv[2]);

    if (err) {
        ERROR_PRINT("ERROR: WRITING BINARY INTO '%s'\n", argv[2]);
        return 1;
    }

    DEBUG_PRINT("\nBINARY WRITTEN INTO THE FILE\n\n");
    printf("%04XH", code_addr + binary_size);

    clean_lines(lines, line_count);
    free(binary);
 
    return 0;
}
