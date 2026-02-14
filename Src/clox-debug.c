#include "chunk.h"
#include "common.h"
#include "clox-debug.h"
#include "stdio.h"
#include "dare.h"

static size_t simple_instruct(const char *instruct_name, size_t offset) {
    printf("| %s\n", instruct_name);
    return offset + 1;
}

static size_t const_instruct(const char *name, chunk *cnk, size_t offset) {
    uint8_t pos = *(uint8_t *)dare_get(&cnk->ops, offset + 1);
    
    printf("| %s: %d -> %f\n", 
            name, 
            pos, 
            *(double *)dare_get(&cnk->vals_const, pos));
    
    return offset + 2;
}

size_t disassemble_instruction(chunk *cnk, size_t offset) {
    static lines *curr_line = NULL; // should probably build this into a debug struct
    if(curr_line == NULL) curr_line = dare_pull(&cnk->lines);

    uintptr_t instruct_ptr = (uintptr_t)dare_get(&cnk->ops, offset); 
    uint8_t instruct = *(uint8_t *)instruct_ptr;

   printf("%04ld", offset);

   do {  
        if(instruct_ptr >= curr_line->start && instruct_ptr <= curr_line->end) {
            printf("|%04ld", curr_line->line_num);
            break;
        } else {
            curr_line = dare_pull(&cnk->lines);
        }

        
    } while(cnk->lines.pull < cnk->lines.size);

   switch(instruct) {
        case OP_RETURN:
            return simple_instruct("OP_RETURN", offset);
        case OP_CONST:
            return const_instruct("OP_CONST", cnk, offset);
        default:
            printf("| UNKNOWN OPCODE: %d\n", instruct);
            return offset + 1;
   }
}

void disassemble_chunk(chunk *cnk, const char *cnk_name) {

    printf("== %s ==\n", cnk_name);
    for(size_t offset = 0; offset < cnk->ops.elements;) {
        offset = disassemble_instruction(cnk, offset);
    }

}
