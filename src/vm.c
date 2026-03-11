#include "./include/vm.h"
#include <stdio.h>
#include <stdlib.h>

static void runtime_error(const char *msg) {
    fprintf(stderr, "Runtime error: %s\n", msg);
    exit(EXIT_FAILURE);
}

void vm_init(VM *vm, Instruction *program, int program_size) {
    vm->program = program;
    vm->program_size = program_size;
    vm->pc = 0;
    vm->running = true;
    stack_init(&vm->stack);
    callstack_init(&vm->callstack);

}

void vm_run(VM *vm) {
    int32_t a, b;
    int ret_addr;

    while (vm->running) {
        if (vm->pc < 0 || vm->pc >= vm->program_size)
            runtime_error("PC out of bounds");

        Instruction instr = vm->program[vm->pc++];

        switch (instr.opcode) {

        /* Stack operations */
        case OP_PUSH:
            if (!stack_push(&vm->stack, instr.operand))
                runtime_error("Stack overflow");
            break;

        case OP_POP:
            if (!stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow");
            break;

        case OP_DUP:
            if (!stack_peek(&vm->stack, &a))
                runtime_error("Stack underflow on DUP");
            stack_push(&vm->stack, a);
            break;

        /* Arithmetic operations */
        case OP_ADD:
            if (!stack_pop(&vm->stack, &b) ||
                !stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on ADD");
            stack_push(&vm->stack, a + b);
            break;

        case OP_SUB:
            if (!stack_pop(&vm->stack, &b) ||
                !stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on SUB");
            stack_push(&vm->stack, a - b);
            break;

        case OP_MUL:
            if (!stack_pop(&vm->stack, &b) ||
                !stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on MUL");
            stack_push(&vm->stack, a * b);
            break;

        case OP_DIV:
            if (!stack_pop(&vm->stack, &b) ||
                !stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on DIV");
            if (b == 0)
                runtime_error("Division by zero");
            stack_push(&vm->stack, a / b);
            break;

        case OP_CMP:
            if (!stack_pop(&vm->stack, &b) ||
                !stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on CMP");
            stack_push(&vm->stack, (a < b) ? 1 : 0);
            break;
        
        case OP_CALL:
            /* Save return address (already incremented PC) */
            if (!callstack_push(&vm->callstack, vm->pc))
                runtime_error("Call stack overflow");
            vm->pc = instr.operand;
            break;

        case OP_RET:
            if (!callstack_pop(&vm->callstack, &ret_addr))
                runtime_error("Call stack underflow on RET");
            vm->pc = ret_addr;
            break;
            
        /* Control flow */
        case OP_JMP:
            if (instr.operand < 0 || instr.operand >= vm->program_size)
                runtime_error("Invalid JMP address");
            vm->pc = instr.operand;
            break;

        case OP_JZ:
            if (!stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on JZ");
            if (a == 0) {
                if (instr.operand < 0 || instr.operand >= vm->program_size)
                    runtime_error("Invalid JZ address");
                vm->pc = instr.operand;
            }
            break;

        case OP_JNZ:
            if (!stack_pop(&vm->stack, &a))
                runtime_error("Stack underflow on JNZ");
            if (a != 0) {
                if (instr.operand < 0 || instr.operand >= vm->program_size)
                    runtime_error("Invalid JNZ address");
                vm->pc = instr.operand;
            }
            break;

        /* Termination */
        case OP_HALT:
            vm->running = false;
            break;

        default:
            runtime_error("Invalid opcode");
        }
    }
}
