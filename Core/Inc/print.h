#ifndef PRINT_H
#define PRINT_H

#include "stm32l4xx_hal.h"
#include "stdint.h"

void print(UART_HandleTypeDef *hlpuart1, const char* str, PRINT_ENDING ending);

typedef enum {
    NEW_LINE,
    NO_NEW_LINE,
} PRINT_ENDING;

#endif