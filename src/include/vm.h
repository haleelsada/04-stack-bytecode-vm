#ifndef VM_H
#define VM_H

#include "instruction.h"
#include "stack.h"
#include "callstack.h"
#include <stdbool.h>

typedef struct {
    Instruction *program;
    int program_size;
    int pc;
    bool running;

    Stack stack;          // operand stack
    CallStack callstack;  // return address stack
} VM;

void vm_init(VM *vm, Instruction *program, int program_size);
void vm_run(VM *vm);

#endif
