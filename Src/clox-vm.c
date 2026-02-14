#include "common.h"
#include "dare.h"
#include "value.h"
#include "clox-vm.h"
#include "stdio.h"
#include "clox-debug.h"

void init_vm(clox_vm *vm) {
}

void deinit_vm(clox_vm *vm) {
}

static interp_result run(clox_vm *vm) {
    #define READ_BYTE(vm) *vm->ip++
    #define READ_CONST(vm) *(val *)dare_get(&vm->cnk->vals_const, READ_BYTE(vm))

    for(;;) {
        uint8_t instruct;
        val v_const;

    #ifdef DEBUG_TRACE_EXEC
        disassemble_instruction(vm->cnk, 
                               (size_t)((void *)vm->ip - vm->cnk->ops.data));
    #endif /* DEBUG_TRACE_EXEC */

        switch(instruct = READ_BYTE(vm)) {
            case OP_RETURN:
                return INTERP_OK;
            
            case OP_CONST:
                v_const = READ_CONST(vm);
                printf("%f\n", v_const);
        }
    }

    #undef READ_BYTE
    #undef READ_CONST
}

interp_result interp(clox_vm *vm, chunk *cnk) {
    vm->cnk = cnk;
    vm->ip = cnk->ops.data;
    return run(vm); 
}
