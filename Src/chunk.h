#ifndef CLOX_CHUNK_H
    #define CLOX_CHUNK_H

#include "common.h"

typedef enum op_code {
    OP_RETURN,
} op_code;

typedef struct chunk {
    size_t elements;
    size_t size;

    uint8_t *ops;
} chunk;

void init_chunk(chunk *cnk);
void deinit_chunk(chunk *cnk);

#endif /* CLOX_CHUNK_H */
