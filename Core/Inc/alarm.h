#ifndef INC_ALARM_H_
#define INC_ALARM_H_

#include <stdint.h>

#define DEFAULT_ALARM_FREQ 880U

void alarm_init(void);

void sound_alarm();

void sound_alarm_freq(uint16_t frequency);

void silence_alarm();

#endif
