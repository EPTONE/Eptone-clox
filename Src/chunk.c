#include "chunk.h"

void init_chunk(chunk *cnk) {
    cnk->elements = 0, cnk->size = 0;
    // cnk->ops = init_stk(ops);
}

void deinit_chunk(chunk *cnk) {
}
