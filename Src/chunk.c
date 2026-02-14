#include "chunk.h"
#include "dare.h"
#include "value.h"

void chunk_init(chunk *cnk) {

    // fix this right here
    cnk->ops_config.type_offset = sizeof(uint8_t);
    cnk->ops_config.size = 12; 
    cnk->ops_config.load = 0.75; 
    cnk->ops_config.expander = 2;

    val_config val_conf = {sizeof(val), 25, 0.75, 2};
    darray_config line_conf = {sizeof(lines), 25, 0.85, 2};

    dare_init(&cnk->ops, &cnk->ops_config);
    
    cnk->current_line = NULL;
    dare_init(&cnk->lines, &line_conf);
    
    val_array_init(&cnk->vals_const, &val_conf);
}

void chunk_deinit(chunk *cnk) {
    dare_deinit(&cnk->ops);
    dare_deinit(&cnk->lines);

    val_array_deinit(&cnk->vals_const);
}

void chunk_write(chunk *cnk, uint8_t *byte, size_t line_num) {
    static size_t line = 0;
    size_t push_pos = dare_push(&cnk->ops, byte);;

    if(line == line_num && cnk->current_line != NULL) {
        cnk->current_line->end = (uintptr_t)dare_get(&cnk->ops, push_pos);
    } else {
        lines l = {(uintptr_t)dare_get(&cnk->ops, push_pos), 
                   (uintptr_t)dare_get(&cnk->ops, push_pos), 
                   line_num};
        
        push_pos = dare_push(&cnk->lines, &l);
        cnk->current_line = dare_get(&cnk->lines, push_pos);

        line = line_num;
    }
    
}

size_t write_const(chunk *cnk, val *data) {
    return write_value(&cnk->vals_const, data);
}
