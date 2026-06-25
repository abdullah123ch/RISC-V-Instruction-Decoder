#include "decoder.h"
#include <stdio.h>
#include <string.h>

int32_t sign_extend(uint32_t val, int bit_width) {
    uint32_t sign_bit = 1U << (bit_width - 1);
    return (int32_t)((val ^ sign_bit) - sign_bit);
}

void decode_instruction(uint32_t raw_word, decoded_instr_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(decoded_instr_t));

    out->raw = raw_word;
    out->opcode = (opcode_t)EXTRACT_BITS(raw_word, 6, 0);
    out->rd     = EXTRACT_BITS(raw_word, 11, 7);
    out->funct3 = EXTRACT_BITS(raw_word, 14, 12);
    out->rs1    = EXTRACT_BITS(raw_word, 19, 15);
    out->rs2    = EXTRACT_BITS(raw_word, 24, 20);
    out->funct7 = EXTRACT_BITS(raw_word, 31, 25);

    switch (out->opcode) {
        case OP_R_TYPE: {
            if (out->funct7 == 0x00) {
                switch (out->funct3) {
                    case 0: strcpy(out->mnemonic, "add"); break;
                    case 1: strcpy(out->mnemonic, "sll"); break;
                    case 2: strcpy(out->mnemonic, "slt"); break;
                    case 3: strcpy(out->mnemonic, "sltu"); break;
                    case 4: strcpy(out->mnemonic, "xor"); break;
                    case 5: strcpy(out->mnemonic, "srl"); break;
                    case 6: strcpy(out->mnemonic, "or");  break;
                    case 7: strcpy(out->mnemonic, "and"); break;
                    default: strcpy(out->mnemonic, "UNKNOWN"); break;
                }
            } else if (out->funct7 == 0x20) {
                switch (out->funct3) {
                    case 0: strcpy(out->mnemonic, "sub"); break;
                    case 5: strcpy(out->mnemonic, "sra"); break;
                    default: strcpy(out->mnemonic, "UNKNOWN"); break;
                }
            } else {
                strcpy(out->mnemonic, "UNKNOWN");
            }
            if (strcmp(out->mnemonic, "UNKNOWN") != 0) {
                sprintf(out->assembly, "%s x%u, x%u, x%u", out->mnemonic, out->rd, out->rs1, out->rs2);
            } else {
                sprintf(out->assembly, "UNKNOWN");
            }
            break;
        }

        case OP_IMM: {
            out->imm = sign_extend(EXTRACT_BITS(raw_word, 31, 20), 12);
            switch (out->funct3) {
                case 0: strcpy(out->mnemonic, "addi"); break;
                case 1: strcpy(out->mnemonic, "slli"); out->imm &= 0x1F; break;
                case 2: strcpy(out->mnemonic, "slti"); break;
                case 3: strcpy(out->mnemonic, "sltiu"); break;
                case 4: strcpy(out->mnemonic, "xori"); break;
                case 5: 
                    if (out->funct7 == 0x00) strcpy(out->mnemonic, "srli");
                    else if (out->funct7 == 0x20) strcpy(out->mnemonic, "srai");
                    out->imm &= 0x1F;
                    break;
                case 6: strcpy(out->mnemonic, "ori");  break;
                case 7: strcpy(out->mnemonic, "andi"); break;
            }
            sprintf(out->assembly, "%s x%u, x%u, %d", out->mnemonic, out->rd, out->rs1, out->imm);
            break;
        }

        case OP_LOAD: {
            out->imm = sign_extend(EXTRACT_BITS(raw_word, 31, 20), 12);
            switch (out->funct3) {
                case 0: strcpy(out->mnemonic, "lb");  break;
                case 1: strcpy(out->mnemonic, "lh");  break;
                case 2: strcpy(out->mnemonic, "lw");  break;
                case 4: strcpy(out->mnemonic, "lbu"); break;
                case 5: strcpy(out->mnemonic, "lhu"); break;
                default: strcpy(out->mnemonic, "UNKNOWN"); break;
            }
            if (strcmp(out->mnemonic, "UNKNOWN") != 0) {
                sprintf(out->assembly, "%s x%u, %d(x%u)", out->mnemonic, out->rd, out->imm, out->rs1);
            } else {
                sprintf(out->assembly, "UNKNOWN");
            }
            break;
        }

        case OP_STORE: {
            uint32_t packed_imm = (EXTRACT_BITS(raw_word, 31, 25) << 5) | EXTRACT_BITS(raw_word, 11, 7);
            out->imm = sign_extend(packed_imm, 12);
            switch (out->funct3) {
                case 0: strcpy(out->mnemonic, "sb"); break;
                case 1: strcpy(out->mnemonic, "sh"); break;
                case 2: strcpy(out->mnemonic, "sw"); break;
                default: strcpy(out->mnemonic, "UNKNOWN"); break;
            }
            if (strcmp(out->mnemonic, "UNKNOWN") != 0) {
                sprintf(out->assembly, "%s x%u, %d(x%u)", out->mnemonic, out->rs2, out->imm, out->rs1);
            } else {
                sprintf(out->assembly, "UNKNOWN");
            }
            break;
        }

        case OP_BRANCH: {
            uint32_t b_imm = (EXTRACT_BITS(raw_word, 31, 31) << 12) |
                             (EXTRACT_BITS(raw_word, 7, 7)   << 11) |
                             (EXTRACT_BITS(raw_word, 30, 25) << 5)  |
                             (EXTRACT_BITS(raw_word, 11, 8)  << 1);
            out->imm = sign_extend(b_imm, 13);
            switch (out->funct3) {
                case 0: strcpy(out->mnemonic, "beq");  break;
                case 1: strcpy(out->mnemonic, "bne");  break;
                case 4: strcpy(out->mnemonic, "blt");  break;
                case 5: strcpy(out->mnemonic, "bge");  break;
                case 6: strcpy(out->mnemonic, "bltu"); break;
                case 7: strcpy(out->mnemonic, "bgeu"); break;
                default: strcpy(out->mnemonic, "UNKNOWN"); break;
            }
            if (strcmp(out->mnemonic, "UNKNOWN") != 0) {
                sprintf(out->assembly, "%s x%u, x%u, %d", out->mnemonic, out->rs1, out->rs2, out->imm);
            } else {
                sprintf(out->assembly, "UNKNOWN");
            }
            break;
        }

        case OP_LUI: {
            strcpy(out->mnemonic, "lui");
            sprintf(out->assembly, "lui x%u, 0x%X", out->rd, (unsigned int)(EXTRACT_BITS(raw_word, 31, 12)));
            break;
        }

        case OP_AUIPC: {
            strcpy(out->mnemonic, "auipc");
            sprintf(out->assembly, "auipc x%u, 0x%X", out->rd, (unsigned int)(EXTRACT_BITS(raw_word, 31, 12)));
            break;
        }

        case OP_JAL: {
            uint32_t j_imm = (EXTRACT_BITS(raw_word, 31, 31) << 20) |
                             (EXTRACT_BITS(raw_word, 19, 12) << 12) |
                             (EXTRACT_BITS(raw_word, 20, 20) << 11) |
                             (EXTRACT_BITS(raw_word, 30, 21) << 1);
            out->imm = sign_extend(j_imm, 21);
            strcpy(out->mnemonic, "jal");
            sprintf(out->assembly, "jal x%u, %d", out->rd, out->imm);
            break;
        }

        case OP_JALR: {
            out->imm = sign_extend(EXTRACT_BITS(raw_word, 31, 20), 12);
            if (out->funct3 == 0) {
                strcpy(out->mnemonic, "jalr");
                sprintf(out->assembly, "jalr x%u, %d(x%u)", out->rd, out->imm, out->rs1);
            } else {
                strcpy(out->mnemonic, "UNKNOWN");
                sprintf(out->assembly, "UNKNOWN");
            }
            break;
        }

        default: {
            strcpy(out->mnemonic, "UNKNOWN");
            sprintf(out->assembly, "UNKNOWN");
            break;
        }
    }
}