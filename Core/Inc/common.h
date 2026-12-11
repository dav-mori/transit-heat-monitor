#ifndef COMMON_H
#define COMMON_H

#include "stm32l4xx_hal.h"

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <stdbool.h>

#define FOUR_BYTE         (32)
#define THREE_BYTE        (24)
#define TWO_BYTE          (16)
#define ONE_BYTE          (8)
#define HALF_BYTE         (4)

#define ONE_DATA_BYTE       (1)
#define TWO_DATA_BYTE       (2)
#define THREE_DATA_BYTE     (3)
#define FOUR_DATA_BYTE      (4)

// asked AI about macro function syntax
#define ASSERT() do { while (1) { toggle_and_wait(); } } while (0) 

uint8_t make_mask_u8(unsigned bit_start, unsigned bit_end);
uint32_t make_mask_u32(unsigned bit_start, unsigned bit_end);

bool get_bit_flag(unsigned bit_index, uint8_t value);

void toggle_and_wait(void);

void doubleToStr(double n, char* res, int afterpoint);

double get_random_double(double min, double max);

#endif
