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

/* Note that the bottom code is AI-generated. It's a double to string converter, which I'm using for the OLED screen. */

// Helper function to reverse a string in place
static void reverse(char* str, int len) {
    int i = 0, j = len - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Helper function to convert an integer into a string
static int intToStr(long long x, char str[], int d) {
    int i = 0;
    if (x == 0) {
        str[i++] = '0';
    }
    while (x > 0) {
        str[i++] = (x % 10) + '0';
        x = x / 10;
    }
    // Pad with leading zeros if needed (useful for fractional parts)
    while (i < d) {
        str[i++] = '0';
    }
    reverse(str, i);
    str[i] = '\0';
    return i;
}

// Main function to convert double to string
void doubleToStr(double n, char* res, int afterpoint) {
    int i = 0;

    // 1. Handle negative numbers
    if (n < 0) {
        res[i++] = '-';
        n = -n;
    }

    // 2. Extract the integer part
    long long ipart = (long long)n;

    // 3. Extract the fractional part
    double fpart = n - (double)ipart;

    // 4. Convert integer part to string
    int intLen = intToStr(ipart, res + i, 0);
    i += intLen;

    // 5. Convert fractional part if decimal places are requested
    if (afterpoint > 0) {
        res[i++] = '.';

        // Multiply fractional part by 10^afterpoint
        long long multiplier = 1;
        for (int j = 0; j < afterpoint; j++) {
            multiplier *= 10;
        }

        // Add 0.5 for standard rounding
        long long fpartInt = (long long)(fpart * multiplier + 0.5);

        // Convert fractional integer to string (padded with leading zeros)
        intToStr(fpartInt, res + i, afterpoint);
    }
}

// looked up how to get random numbers for testing
double get_random_double(double min, double max) {
    double scale = rand() / (double) RAND_MAX; // Normalized between 0.0 and 1.0
    return min + scale * (max - min);          // Scaled to [min, max]
}