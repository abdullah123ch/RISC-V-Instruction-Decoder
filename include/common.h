#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stddef.h>

#define MEMORY_MAX_SIZE 65536 // 64KB memory array space

// Function-like macro to extract variable bit slices [high:low]
#define EXTRACT_BITS(val, high, low) (((val) >> (low)) & ((1U << ((high) - (low) + 1)) - 1))

// Core RV32I Base Opcode Map
typedef enum {
    OP_LOAD   = 0x03, 
    OP_IMM    = 0x13, 
    OP_AUIPC  = 0x17, 
    OP_STORE  = 0x23, 
    OP_R_TYPE = 0x33, 
    OP_LUI    = 0x37, 
    OP_BRANCH = 0x63, 
    OP_JALR   = 0x67, 
    OP_JAL    = 0x6F, 
    OP_SYSTEM = 0x73  
} opcode_t;

// Decoded instruction model configuration packet
typedef struct {
    uint32_t raw;
    opcode_t opcode;
    uint8_t rd;
    uint8_t funct3;
    uint8_t rs1;
    uint8_t rs2;
    uint8_t funct7;
    int32_t imm; // Properly sign-extended immediate value
    char mnemonic[32];
    char assembly[64];
} decoded_instr_t;

#endif