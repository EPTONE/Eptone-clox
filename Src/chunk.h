#ifndef CLOX_CHUNK_H
    #define CLOX_CHUNK_H

#include "common.h"
#include "dare.h"
#include "value.h"
#include <stdint.h>

typedef darray line_nums;

typedef enum op_code {
    OP_RETURN,
    OP_CONST,
} op_code;

typedef struct lines {
    uintptr_t start, end;
    size_t line_num;
} lines;

typedef struct chunk {

    darray_config ops_config;
    darray ops; // uint8_t
    
    val_array vals_const; // double 
    
    lines *current_line;
    line_nums lines;

} chunk;

void chunk_init(chunk *cnk);
void chunk_deinit(chunk *cnk);

void chunk_write(chunk *cnk, uint8_t *byte, size_t line_num);
size_t write_const(chunk *cnk, val *data);

#endif /* CLOX_CHUNK_H */
