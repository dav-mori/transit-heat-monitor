#ifndef OLED_H
#define OLED_H

#include "ssd1306.h"
#include "ssd1306_fonts.h"

#include "common.h"

#include <float.h>

void oled_init(void);
void imax_init(void);

void plot_data(double* data, size_t data_len, size_t window, uint8_t head_index);

#endif
