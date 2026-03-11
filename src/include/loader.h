#ifndef LOADER_H
#define LOADER_H

#include "instruction.h"

/*
 * Loads bytecode from file into an Instruction array.
 * Returns number of instructions loaded.
 * On failure, returns -1.
 */
int load_bytecode(const char *filename, Instruction **out_program);

#endif
