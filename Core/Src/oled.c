#include "oled.h"

void oled_init(void) {
    ssd1306_Init();
    ssd1306_Fill(White);
    ssd1306_UpdateScreen();
}