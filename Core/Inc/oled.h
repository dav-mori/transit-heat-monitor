#ifndef OLED_H
#define OLED_H

#include "ssd1306.h"
#include "ssd1306_fonts.h"

#include "common.h"

#include <float.h>

void oled_init(void);
void plot_data(double* data, uint8_t len);
#endif