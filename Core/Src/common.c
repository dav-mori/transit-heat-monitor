#include "common.h"

/* Note that this function was AI generated. Initially, I tried to create my own mask function, but ran into an infinite loop, so I looked up a proper way to create bitmasks */
uint8_t make_mask_u8(unsigned bit_start, unsigned bit_end) {
    unsigned width = bit_end - bit_start + 1U;
    uint8_t mask_in_lsb = (uint8_t)((1U << width) - 1U);
    return (uint8_t)(mask_in_lsb << bit_start);
}