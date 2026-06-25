#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int load_hex_file(const char *filename, uint8_t *memory, size_t mem_size) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Fatal: Error opening input hex file");
        return -1;
    }

    char line[64];
    size_t addr = 0;

    while (fgets(line, sizeof(line), fp) && (addr + 3 < mem_size)) {
        if (line[0] == '\n' || line[0] == '\r') continue;

        uint32_t word = (uint32_t)strtoul(line, NULL, 16);

        // Enforce Little-Endian storage layout bytes
        memory[addr + 0] = (uint8_t)(word & 0xFFU);
        memory[addr + 1] = (uint8_t)((word >> 8) & 0xFFU);
        memory[addr + 2] = (uint8_t)((word >> 16) & 0xFFU);
        memory[addr + 3] = (uint8_t)((word >> 24) & 0xFFU);
        addr += 4;
    }

    fclose(fp);
    return (int)(addr / 4); // Returns word element count
}