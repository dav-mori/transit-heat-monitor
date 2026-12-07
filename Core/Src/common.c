#include "common.h"

/* Note that this function was AI generated. Initially, I tried to create my own mask function, but ran into an infinite loop, so I looked up a proper way to create bitmasks */
uint8_t make_mask_u8(unsigned bit_start, unsigned bit_end) {
    unsigned width = bit_end - bit_start + 1U;
    uint8_t mask_in_lsb = (uint8_t)((1U << width) - 1U);
    return (uint8_t)(mask_in_lsb << bit_start);
}

uint32_t make_mask_u32(unsigned bit_start, unsigned bit_end) {
    unsigned width = bit_end - bit_start + 1U;
    uint32_t mask_in_lsb = (uint32_t)((1U << width) - 1U);
    return (uint32_t)(mask_in_lsb << bit_start);
}

bool get_bit_flag(unsigned bit_index, uint8_t value) {
    return (bool) ((value >> bit_index) & 1U);
}

void toggle_and_wait(void) {
    HAL_GPIO_TogglePin(GPIOB, 128);
    #define BIG_NUMBER 1000000
    for (volatile int i = 0; i < BIG_NUMBER; i++) {
      i++;
    }
}