# Stack-Based Bytecode Virtual Machine (C)

Stack-based bytecode virtual machine and assembler. The VM interprets a linear bytecode
stream with arithmetic, control flow, function calls/returns, and global memory operations.

## Components

- `assembler`: assembles `.asm` source into `.bc` bytecode
- `vm`: executes `.bc` bytecode programs

## VM Architecture (High Level)

- **Program Counter (PC)**: points to the next instruction byte in the bytecode stream.
  Sequential execution increments PC; control-flow instructions overwrite PC.
- **Operand stack**: primary computation model. Instructions pop operands and push results,
  avoiding general-purpose registers.
- **Return stack**: supports `CALL`/`RET` by storing return addresses (enables nesting and
  recursion without mixing with operands).
- **Global memory array**: fixed-size indexed storage used by explicit `LOAD`/`STORE`.

## Instruction Dispatch

Fetch-decode-execute loop implemented via a central `switch` on opcode values:

1. Fetch opcode at `PC`
2. Decode and execute the matching handler
3. Advance `PC` (or jump/call/return to overwrite it)

Instructions with immediate operands explicitly advance PC to consume operand bytes.

## Call/Return Semantics

- `CALL <addr>`: push `(PC + 1)` (next-instruction address) onto the return stack, then set
  `PC = <addr>`.
- `RET`: pop the return address from the return stack and restore it into `PC`.

## Prerequisites

- Linux (or any POSIX-like environment)
- GCC toolchain

## Build

```bash
make
```

## Run

1) Assemble:

```bash
./assembler tests/valid/p1.asm tests/valid/p1.bc
```

2) Execute:

```bash
./vm tests/valid/p1.bc
```

The `tests/` directory also contains prebuilt `.bc` programs for basic arithmetic/loops.

## Project Layout

- `src/vm.c`: VM execution loop and opcode semantics
- `src/stack.c`: operand stack implementation
- `src/callstack.c`: return stack implementation
- `src/loader.c`: bytecode loading utilities
- `src/main.c`: VM entry point / CLI
- `src/assembler.c`: assembler for `.asm` -> `.bc`
- `src/include/*.h`: module interfaces and instruction definitions
- `tests/valid/`: valid assembly test programs
- `tests/invalid/`: invalid assembly inputs (negative tests)
- `tests/*.bc`: sample bytecode programs used for performance/demo

## Known Limitations / Extensions

- Global memory is fixed-size (no dynamic allocation, no scoped locals, no protection)
- Instruction set is intentionally small (no I/O primitives or rich data structures)
- Performance could be improved with threaded dispatch or JIT-style translation
