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

/*

get_digit gives the base 10 digit for some binary number. 

For example, if I want digit_index 0 from 0b10001000, which is 136 in decimal, I should get back 6.

*/
static char get_digit(uint32_t data, uint8_t digit_index) {
    // char first_digit = (data / 100) + '0'; --> (data / (10^2)) % 10 + '0'
    // char second_digit = ((data / 10) % 10) + '0'; --> (data / (10^1)) % 10 + '0'
    // char third_digit = (data % 10) + '0'; --> (data / (10^0)) % 10

    // I asked AI for help looking into how the pow() function works. My UART wasn't working. 

    return (char)(((data / (uint32_t)(pow(10.0, (double)digit_index) + 0.5)) % 10) + '0');
}

void print_data(UART_HandleTypeDef *hlpuart1, const char* str, print_ending_e ending, uint32_t data, uint8_t num_bytes) {

#define ONE_BYTE_BASE_10_LEN        (3)
#define TWO_BYTE_BASE_10_LEN        (5)
#define THREE_BYTE_BASE_10_LEN      (8)
#define FOUR_BYTE_BASE_10_LEN       (10)

    if (str == NULL) {
        return;
    }

    // Code became very repetitive with digits, so asked AI and it suggested to use array, so going with that approach 
    char digits[10];

    for (int8_t i = 0; i < sizeof(digits); i++) {
        digits[i] = get_digit(data, i);
    }

    for (int8_t i = 0; i < sizeof(digits); i++) {
        if (digits[i] == '0') {
            digits[i] = ' ';
        }
        else {
            break;
        }
    }

    char* data_str = malloc(ONE_BYTE_BASE_10_LEN); 

    for (size_t i = 0; i < ONE_BYTE_BASE_10_LEN; i++) {
        data_str[i] = digits[i];
    }   

    data_str[ONE_BYTE_BASE_10_LEN] = '\0';

    // write to screen
    uart_transmit(hlpuart1, str);
    uart_transmit(hlpuart1, (const char*) data_str);

    if (ending == NEW_LINE) {
        uart_transmit(hlpuart1, "\r\n");
    }

    free(data_str);
}

