#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <stdint.h>

/*
 * Opcode definitions for the Lab-4 Bytecode VM
 * All opcodes are 1 byte wide.
 */

typedef enum {
    /* Data movement & stack management */
    OP_PUSH  = 0x01,  // PUSH <int32>
    OP_POP   = 0x02,  // POP
    OP_DUP   = 0x03,  // DUP
    OP_HALT  = 0xFF,  // HALT

    /* Arithmetic & logical operations */
    OP_ADD   = 0x10,  // ADD
    OP_SUB   = 0x11,  // SUB
    OP_MUL   = 0x12,  // MUL
    OP_DIV   = 0x13,  // DIV
    OP_CMP   = 0x14,  // CMP (a < b ? 1 : 0)

    /* Control flow */
    OP_JMP   = 0x20,  // JMP <addr>
    OP_JZ    = 0x21,  // JZ <addr>
    OP_JNZ   = 0x22,  // JNZ <addr>

    /* Memory operations */
    OP_STORE = 0x30,  // STORE <idx>
    OP_LOAD  = 0x31,  // LOAD <idx>

    /* Function calls */
    OP_CALL  = 0x40,  // CALL <addr>
    OP_RET   = 0x41   // RET

} Opcode;

/*
 * Instruction format:
 * opcode : 1 byte
 * operand : optional (int32_t), depending on opcode
 */
typedef struct {
    uint8_t opcode;
    int32_t operand;   // valid only if opcode expects an operand
} Instruction;

typedef struct {
    const char *mnemonic;
    uint8_t opcode;
    int has_operand;
} inst_map;

/*
 * Utility macros to classify instructions
 */
#define HAS_OPERAND(op) \
    ((op) == OP_PUSH  || (op) == OP_JMP  || (op) == OP_JZ   || \
     (op) == OP_JNZ   || (op) == OP_STORE|| (op) == OP_LOAD|| \
     (op) == OP_CALL)

#endif /* INSTRUCTION_H */
