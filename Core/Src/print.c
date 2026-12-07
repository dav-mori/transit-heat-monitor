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

print_error_e print_data(UART_HandleTypeDef *hlpuart1, const char* str, print_ending_e ending, uint32_t data, uint8_t num_bytes) {

#define ONE_BYTE_BASE_10_LEN        (3)
#define TWO_BYTE_BASE_10_LEN        (5)
#define THREE_BYTE_BASE_10_LEN      (8)
#define FOUR_BYTE_BASE_10_LEN       (10)

    if (str == NULL) {
        return STRING_IS_EMPTY;
    }

    /* TODO: Check for error when user doesn't allocate enough bytes or maybe too many bytes */

    uint8_t base_10_malloc_bytes = 0;

    switch(num_bytes) {
        case ONE_DATA_BYTE: 
            base_10_malloc_bytes = ONE_BYTE_BASE_10_LEN;
            break;

        case TWO_DATA_BYTE:
            base_10_malloc_bytes = TWO_BYTE_BASE_10_LEN;
            break;

        case THREE_DATA_BYTE:
            base_10_malloc_bytes = THREE_BYTE_BASE_10_LEN;
            break;

        case FOUR_DATA_BYTE:
            base_10_malloc_bytes = FOUR_BYTE_BASE_10_LEN;
            break;

        default: 
            break;
    }

    // Code became very repetitive with digits, so asked AI and it suggested to use array, so going with that approach 
    char digits[10];

    for (int8_t i = 0; i < sizeof(digits); i++) {
        digits[i] = get_digit(data, i);
    }

    char* data_str = malloc(base_10_malloc_bytes); 

    for (size_t i = 0; i < base_10_malloc_bytes; i++) {
        data_str[i] = digits[base_10_malloc_bytes - 1 - i];
    }   

    for (int8_t i = 0; i < sizeof(data_str); i++) {
        if (data_str[i] == '0') {
            data_str[i] = ' ';
        }
        else {
            break;
        }
    }

    data_str[base_10_malloc_bytes] = '\0';

    // write to screen
    uart_transmit(hlpuart1, str);
    uart_transmit(hlpuart1, (const char*) data_str);

    if (ending == NEW_LINE) {
        uart_transmit(hlpuart1, "\r\n");
    }

    free(data_str);

    return SUCCESS;
}

