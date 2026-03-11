#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "./include/instruction.h"

inst_map instruction_set[] = {
    {"PUSH",0x01,1},{"POP",0x02,0},{"DUP",0x03,0},
    {"ADD",0x10,0},{"SUB",0x11,0},{"MUL",0x12,0},
    {"DIV",0x13,0},{"CMP",0x14,0},
    {"JMP",0x20,1},{"JZ",0x21,1},{"JNZ",0x22,1},
    {"STORE",0x30,1},{"LOAD",0x31,1},
    {"CALL",0x40,1},{"RET",0x41,0},
    {"HALT",0xFF,0}
};


inst_map* find_instr(char *mnemonic) {
    for (int i = 0; i < (int)(sizeof(instruction_set)/sizeof(inst_map)); i++)
        if (strcmp(instruction_set[i].mnemonic, mnemonic) == 0)
            return &instruction_set[i];
    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc==1){
        printf("Usage: ./assembler <path/to/input_file.asm> <path/to/output_file.bc>\n");
        exit(1);
    }    
    FILE *in = fopen(argv[1], "r");

    if(argc==3) {}
    
    else{
        printf("Usage: ./assembler <input_file.asm> <output_file.bc>");
        exit(1);  
    }

    FILE *out = fopen(argv[2], "wb");

    char line[128], mnemonic[32];
    int32_t operand;

    while (fgets(line, sizeof(line), in)) {
        if (line[0] == ';' || strlen(line) <= 1) continue;

        int count = sscanf(line, "%s %d", mnemonic, &operand);
        inst_map *inst = find_instr(mnemonic);

        if (!inst) {
            printf("Unknown instruction: %s\n", mnemonic);
            exit(1);
        }

        fwrite(&inst->opcode, 1, 1, out);

        if (inst->has_operand && count == 2)
            fwrite(&operand, 4, 1, out);
    }

    fclose(in);
    fclose(out);
    return 0;
}

