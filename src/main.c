#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "memory.h"
#include "decoder.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hex_program_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint8_t *sim_memory = (uint8_t *)calloc(MEMORY_MAX_SIZE, sizeof(uint8_t));
    if (!sim_memory) {
        fprintf(stderr, "Fatal error: Failed allocating sim memory space.\n");
        return EXIT_FAILURE;
    }

    int total_words = load_hex_file(argv[1], sim_memory, MEMORY_MAX_SIZE);
    if (total_words < 0) {
        free(sim_memory);
        return EXIT_FAILURE;
    }

    printf("RISC-V RV32I Instruction Decoder\n");
    printf("Loaded %d instructions from %s\n\n", total_words, argv[1]);
    printf("%-12s %-12s %s\n", "Addr", "Hex", "Assembly");
    printf("--------------------------------------------------\n");

    int valid_count = 0;
    int unknown_count = 0;

    for (int i = 0; i < total_words; i++) {
        uint32_t current_pc = i * 4;
        
        // Reconstruct raw memory words from Little-Endian layout positions
        uint32_t raw_word = ((uint32_t)sim_memory[current_pc + 0])        |
                            ((uint32_t)sim_memory[current_pc + 1] << 8)  |
                            ((uint32_t)sim_memory[current_pc + 2] << 16) |
                            ((uint32_t)sim_memory[current_pc + 3] << 24);

        decoded_instr_t instr_info;
        decode_instruction(raw_word, &instr_info);

        if (strcmp(instr_info.mnemonic, "UNKNOWN") == 0) {
            unknown_count++;
        } else {
            valid_count++;
        }

        printf("0x%04X       %08X     %s\n", current_pc, raw_word, instr_info.assembly);
    }

    printf("\nDecoded %d instructions (%d valid, %d unknown)\n", 
           total_words, valid_count, unknown_count);

    free(sim_memory);
    return EXIT_SUCCESS;
}