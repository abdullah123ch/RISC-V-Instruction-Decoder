#ifndef DECODER_H
#define DECODER_H

#include "common.h"

void decode_instruction(uint32_t raw_word, decoded_instr_t *out);
int32_t sign_extend(uint32_t val, int bit_width);

#endif