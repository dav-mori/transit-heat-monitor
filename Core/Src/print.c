#include "print.h"

void print(UART_HandleTypeDef *hlpuart1, const char* str, PRINT_ENDING ending) {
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

static void uart_transmit(UART_HandleTypeDef *hlpuart1, const char* str) {
    if (str == NULL) {
        return;
    }

    HAL_UART_Transmit(&hlpuart1, (uint8_t*)str, strlen(str), HAL_MAX_DELAY);
}
