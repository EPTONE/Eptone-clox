#ifndef CLOX_DEBUG_H
    #define CLOX_DEBUG_H

#include "chunk.h"

void disassemble_chunk(chunk *cnk, const char *cnk_name);
size_t disassemble_instruction(chunk *cnk, size_t offset);

#endif /* CLOX-DEBUG_H */
