#ifndef SYMTAB_H
#define SYMTAB_H

#include "hardware.h"
#include "text_processing.h"

#define VARS_SIZE      256

typedef struct {
    char keyword[KEYWORD_SIZE];
    uint16_t code;
} symtab_t;

extern symtab_t op_tab[14];

extern symtab_t reg_tab[16];

extern symtab_t mf_tab[8];

extern symtab_t af_tab[1];

extern symtab_t tf_tab[2];

extern symtab_t var_tab[VARS_SIZE];

#endif
