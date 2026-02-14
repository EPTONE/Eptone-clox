#include "clox-vm.h"
#include "common.h"
#include "chunk.h"
#include "dare.h"
#include <stdint.h>
#include <stdio.h>
#include "clox-debug.h"
#include "value.h"

int main(int argc, char **argv) { 
    chunk m_cnk;
    chunk_init(&m_cnk);

    clox_vm m_vm;
    init_vm(&m_vm);

    uint8_t op;
    
    op = OP_CONST;
    val const_v = 32.2255;
    size_t index = write_const(&m_cnk, &const_v);
    chunk_write(&m_cnk, &op, 1);
    chunk_write(&m_cnk, (uint8_t *)&index, 1); 

    const_v = 45.221;
    index = write_const(&m_cnk, &const_v);
    chunk_write(&m_cnk, &op, 2);
    chunk_write(&m_cnk, (uint8_t *)&index, 2);

    const_v = 1002.221;
    index = write_const(&m_cnk, &const_v);
    chunk_write(&m_cnk, &op, 3);
    chunk_write(&m_cnk, (uint8_t *)&index, 3);

    op = OP_RETURN;
    chunk_write(&m_cnk, &op, 4);

    interp(&m_vm, &m_cnk);

    //disassemble_chunk(&m_cnk, "main");

    deinit_vm(&m_vm);
    chunk_deinit(&m_cnk);
    return 0;
}
