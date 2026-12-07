#ifndef PRINT_H
#define PRINT_H

#include "stm32l4xx_hal.h"
#include "stdint.h"

#include <stdio.h>
#include <string.h>

typedef enum {
    NEW_LINE,
    NO_NEW_LINE,
} print_ending_e;

typedef enum {
    PRINT_SUCCESS,
    NEED_MORE_BYTE_ALLOCATION,
    STRING_IS_EMPTY,
} print_error_e;

void print(UART_HandleTypeDef *hlpuart1, const char* str, print_ending_e ending);
print_error_e print_data(UART_HandleTypeDef *hlpuart1, const char* str, print_ending_e ending, uint32_t data, uint8_t num_bytes);

#endif