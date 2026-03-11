#include "./include/loader.h"
#include <stdio.h>
#include <stdlib.h>

int load_bytecode(const char *filename, Instruction **out_program) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return -1;
    }

    size_t capacity = 64;
    size_t count = 0;
    Instruction *program = malloc(capacity * sizeof(Instruction));
    if (!program) {
        fclose(fp);
        return -1;
    }

    while (1) {
        uint8_t opcode;
        if (fread(&opcode, 1, 1, fp) != 1)
            break; // EOF

        if (count >= capacity) {
            capacity *= 2;
            Instruction *tmp =
                realloc(program, capacity * sizeof(Instruction));
            if (!tmp) {
                free(program);
                fclose(fp);
                return -1;
            }
            program = tmp;
        }

        program[count].opcode = opcode;
        program[count].operand = 0;

        if (HAS_OPERAND(opcode)) {
            if (fread(&program[count].operand,
                      sizeof(int32_t), 1, fp) != 1) {
                free(program);
                fclose(fp);
                return -1;
            }
        }

        count++;
    }

    fclose(fp);
    *out_program = program;
    return (int)count;
}
