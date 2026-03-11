#define _POSIX_C_SOURCE 200809L

#include <time.h>
#include "./include/vm.h"
#include "./include/loader.h"
#include <stdio.h>
#include <stdlib.h>

static double now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <bytecode-file>\n", argv[0]);
        return 1;
    }

    Instruction *program = NULL;
    int program_size = load_bytecode(argv[1], &program);
    if (program_size <= 0) {
        fprintf(stderr, "Failed to load bytecode\n");
        return 1;
    }

    VM vm;
    double start = now_ms();
    vm_init(&vm, program, program_size);
    vm_run(&vm);
    double end = now_ms();

    printf("Execution time: %.5f ms\n", end - start);

    /* Print top of stack (if any) */
    int32_t result;
    if (stack_pop(&vm.stack, &result))
        printf("Result = %d\n", result);

    free(program);
    return 0;
}



// int main() {
//     Instruction program[] = {

//         // example 1: program to compute 5 * 3
//         // {OP_PUSH, 5},
//         // {OP_DUP,  0},
//         // {OP_MUL,  0},
//         // {OP_PUSH, 3},
//         // {OP_MUL,  0},
//         // {OP_HALT, 0}

//         // example 2: program to compute 2 * 3 using a function call
//         /* main */
//         {OP_CALL, 4},   // call f()
//         {OP_HALT, 0},

//         /* padding */
//         {OP_HALT, 0},
//         {OP_HALT, 0},

//         /* f(): multiply 2 * 3 */
//         {OP_PUSH, 2},
//         {OP_PUSH, 3},
//         {OP_MUL,  0},
//         {OP_RET,  0}
//     };

//     VM vm;
//     vm_init(&vm, program, sizeof(program) / sizeof(program[0]));
//     vm_run(&vm);

//     int32_t result;
//     if (stack_pop(&vm.stack, &result))
//         printf("Result = %d\n", result);

//     return 0;
// }
