#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdlib.h>

#define FOUR_BYTE         (32)
#define THREE_BYTE        (24)
#define TWO_BYTE          (16)
#define ONE_BYTE          (8)
#define HALF_BYTE         (4)

uint8_t make_mask_u8(unsigned bit_start, unsigned bit_end);
uint32_t make_mask_u32(unsigned bit_start, unsigned bit_end);

bool get_bit_flag(unsigned bit_index, uint8_t value);

#endif