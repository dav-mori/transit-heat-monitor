#include "print.h"
#include "common.h"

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

void print_data(UART_HandleTypeDef *hlpuart1, const char* str, print_ending_e ending, uint8_t data) {

#define ONE_BYTE_BASE_10_LEN 3

    if (str == NULL) {
        return;
    }

    char* data_str = malloc(ONE_BYTE_BASE_10_LEN); 

    char first_digit = (data / 100) + '0';
    char second_digit = ((data / 10) % 10) + '0';
    char third_digit = (data % 10) + '0';

    data_str[0] = first_digit;
    data_str[1] = second_digit;
    data_str[2] = third_digit;

    if (ending == NEW_LINE) {
        uart_transmit(hlpuart1, str);
        uart_transmit(hlpuart1, (const char*) data_str);
        uart_transmit(hlpuart1, "\r\n");
    }
    
    else if (ending == NO_NEW_LINE) {
        uart_transmit(hlpuart1, str);
        uart_transmit(hlpuart1, (const char*) data_str);
    }

    free(data_str);
}

