#ifndef INC_BATTERY_H_
#define INC_BATTERY_H_

#include <stdint.h>

#define BATTERY_INPUT_MAX 4200

void battery_init(void);

uint16_t battery_read(void);

#endif
