#include "oled.h"

#define X_AXIS_LEN 50
#define Y_AXIS_LEN 40
#define DOUBLE_BUFFER 15
#define SMALL_BUFFER 2
#define LARGE_BUFFER 5
#define X_AXIS_INCREMENT 5 // gives 10 values
#define X_AXIS_INCREMENT_MARK_SIZE 1

#define X_AXIS_LONG_LEN 80

#define DATA_LEN 10
#define LONG_DATA_LEN 16

extern volatile bool imax_on;

static void draw_short_axis(void) {
    ssd1306_SetCursor(0, 0);
    ssd1306_WriteString("WGBT(C)", Font_6x8, White);
    ssd1306_Line(10, 10, 10, 10 + Y_AXIS_LEN, White);
    
    ssd1306_SetCursor(10 + X_AXIS_LEN + SMALL_BUFFER, 10 + Y_AXIS_LEN - LARGE_BUFFER);
    ssd1306_WriteString("Time(s)", Font_6x8, White);
    ssd1306_Line(10, 10 + Y_AXIS_LEN, 10 + X_AXIS_LEN, 10 + Y_AXIS_LEN, White);

    // X-axis marks
    for (size_t i = 1; i < (X_AXIS_LEN / X_AXIS_INCREMENT) + 1; i++) {
        ssd1306_Line(10 + i * X_AXIS_INCREMENT, 10 + Y_AXIS_LEN - X_AXIS_INCREMENT_MARK_SIZE,
             10 + i * X_AXIS_INCREMENT, 10 + Y_AXIS_LEN + X_AXIS_INCREMENT_MARK_SIZE, White);
    }
}

static void draw_long_axis(void) {
    ssd1306_SetCursor(0, 0);
    ssd1306_WriteString("WGBT(C)", Font_6x8, White);
    ssd1306_Line(10, 10, 10, 10 + Y_AXIS_LEN, White);
    
    ssd1306_SetCursor(10 + X_AXIS_LONG_LEN + SMALL_BUFFER, 10 + Y_AXIS_LEN - LARGE_BUFFER);
    ssd1306_WriteString("Time(s)", Font_6x8, White);
    ssd1306_Line(10, 10 + Y_AXIS_LEN, 10 + X_AXIS_LONG_LEN, 10 + Y_AXIS_LEN, White);

    // X-axis marks
    for (size_t i = 1; i < (X_AXIS_LONG_LEN / X_AXIS_INCREMENT) + 1; i++) {
        ssd1306_Line(10 + i * X_AXIS_INCREMENT, 10 + Y_AXIS_LEN - X_AXIS_INCREMENT_MARK_SIZE,
             10 + i * X_AXIS_INCREMENT, 10 + Y_AXIS_LEN + X_AXIS_INCREMENT_MARK_SIZE, White);
    }
}

static void draw_average_label(void) {
    ssd1306_SetCursor(10 + Y_AXIS_LEN, 0);
    ssd1306_WriteString("Average(C):", Font_7x10, White);
}

static void draw_average(double wgbt_average) {
    char data_str[32];
    doubleToStr(wgbt_average, data_str, 1);
    ssd1306_SetCursor(10 + Y_AXIS_LEN + DOUBLE_BUFFER, DOUBLE_BUFFER);
    ssd1306_WriteString(data_str, Font_11x18, White);
}

/* Note that the data must fall between
    Bottom left corner: (10, 50) and 
    Top right corner: (60, 10) */
void oled_init(void) {
    ssd1306_Init();
    ssd1306_Fill(Black);
    
    draw_short_axis();
    draw_average_label();

    ssd1306_UpdateScreen();
}

void imax_init(void) {
	ssd1306_Fill(Black);
	draw_long_axis();
	ssd1306_UpdateScreen();
}

static void reset(void) {
    ssd1306_Fill(Black);
    ssd1306_SetCursor(0, 0);
}

void plot_data(double* data, size_t data_len, size_t window, uint8_t head_index) {
    if (data == NULL || data_len == 0 || window == 0) {
        return;
    }

    ssd1306_Fill(Black);
    if (imax_on) {
    	draw_long_axis();
    } else {
    	draw_short_axis();
    	draw_average_label();
    }

    // find the lowest and the highest value in the data segment

    double low = DBL_MAX;
    double high = -DBL_MAX;
    for (size_t i = 0; i < window; i++) {
    	size_t idx = (head_index + i) % data_len;

        if (low > data[idx]) {
            low = data[idx];
        }

        if (high < data[idx]) {
            high = data[idx];
        }
    }

    // Note that I used to have like 40 if/else statements and asked AI about how I coudl simplify my code since it was super repetitive

    // create buckets for the data values
    double increment = (high - low) / (double)Y_AXIS_LEN;

    double count = 0.0;

    for (size_t i = 0; i < window; i++) {
    	size_t idx = (head_index + i) % data_len;
		const int NUM_INCREMENTS = 40;
		int x = 10 + (i + 1) * X_AXIS_INCREMENT;

		count += data[idx];

		for (size_t k = 0; k < NUM_INCREMENTS; k++) {
			float bin_min = low + k * increment;
			float bin_max = low + (k + 1) * increment;

			if ((data[idx] >= bin_min) && (data[idx] <= bin_max)) {
				// draw a rectangle that's black to reset the data point
				ssd1306_DrawRectangle(x, 10, x, 10 + Y_AXIS_LEN, Black);

				uint8_t y = 10 + Y_AXIS_LEN - k;
				ssd1306_DrawPixel(x, y, White);
				break;
			}
		}
    }

	if (!imax_on) {
		double average = count / ((double) window);
		draw_average(average);
		ssd1306_DrawPixel(50, 50, White);
	}

    ssd1306_UpdateScreen();
}
