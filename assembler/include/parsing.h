#ifndef PARSING_H
#define PARSING_H

#include "symtab.h"

#define REG_STR_LEN      2
#define OP_STR_LEN       3
#define FLAG_STR_LEN     3
#define SIZE_STR_LEN     4
#define HEX_STR_LEN      5

int parse_hex(char* str, uint16_t* num_ptr);

int parse_dec(char* str, uint16_t *num_ptr);

int is_op(char *str);

int parse_op(char *str, uint16_t *op_ptr);

int is_set_data(char *str);

int parse_reg(char *str, uint16_t *reg_ptr);

int parse_flags(char *str, symtab_t *tab, int map_size, uint8_t *flags_ptr);

int resolve_var(char *str, uint16_t* val_ptr);

int parse_label(char **tokens);

int parse_def(char **tokens, uint16_t *hex_ptr);

int parse_code_section(char **tokens, uint16_t *start_addr);

int parse_data_section(char **tokens);

char* parse_set_data(char **tokens, int *data_size_ptr);

int parse_insn(char **tokens, uint32_t *insn_ptr);

#endif
