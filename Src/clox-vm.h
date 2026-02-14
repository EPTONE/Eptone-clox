#ifndef CLOX_VM_H
    #define CLOX_VM_H

#include "common.h"
#include "chunk.h"

typedef struct clox_vm {
   chunk *cnk;
   uint8_t *ip;
} clox_vm;

typedef enum interp_result {
    INTERP_OK,
    INTERP_COMPILE_ERR,
    INTERP_RUNTIME_ERR,
} interp_result;

void init_vm(clox_vm *vm);
void deinit_vm(clox_vm *vm);
interp_result interp(clox_vm *vm, chunk *cnk);

#endif /* CLOX_VM_H */
