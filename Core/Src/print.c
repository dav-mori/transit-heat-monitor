#include "print.h"

static void uart_transmit(UART_HandleTypeDef *hlpuart1, const char* str) {
    if (str == NULL) {
        return;
    }   

    HAL_UART_Transmit(hlpuart1, (uint8_t*)str, (uint16_t) strlen(str), HAL_MAX_DELAY);
}

void print(UART_HandleTypeDef *hlpuart1, const char* str, print_ending_e ending) {
    if (str == NULL) {
        return;
    }

    if (ending == NEW_LINE) {
        uart_transmit(hlpuart1, str);
        uart_transmit(hlpuart1, "\r\n");
    }
    
    else if (ending == NO_NEW_LINE) {
        uart_transmit(hlpuart1, str);
    }
}

