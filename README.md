# RV32I Instruction Decoder

A high-performance, modular command-line tool written in C to parse and decode raw RISC-V RV32I machine code binaries into human-readable assembly instructions. This project serves as an architectural front-end for software-defined ISA modeling and hardware emulation.

## Directory Structure

* `include/` - Shared macros, architecture enums, and module header files.
* `src/` - Implementation source code (main engine, decoder lookup, memory pipeline).
* `test/programs/` - Hex instruction stream image verification arrays.
* `docs/` - Internal design logs and bit-slicing logic references.

## Build Requirements

* Linux/Unix development environment (or WSL on Windows).
* GCC compiler with C11 support.
* GNU Make.
* Valgrind (optional, for memory leak checking).

## Compile & Build Instructions

Compile the codebase using the strict compilation flags specified by the module guidelines:

```bash
# Build the production executable binary
make

# Clean up all temporary object configurations and binary files
make clean