#include "alarm.h"
#include "main.h"
#include <stdbool.h>

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim7;

#define ALARM_TIMER_CLOCK 4000000U
#define ALARM_CHANNEL DAC_CHANNEL_1

#define DAC_MAX_VALUE 4095U
#define WAVEFORM_SIZE 64U

static uint32_t waveform[WAVEFORM_SIZE];
static bool alarm_active = false;

void alarm_init(void) {
	for (uint32_t i = 0; i < WAVEFORM_SIZE; i++) {
		waveform[i] = (i % 2U) ? DAC_MAX_VALUE : 0U;
	}

	HAL_TIM_Base_Stop(&htim7);
	alarm_active = false;
}

void sound_alarm(void) {
	sound_alarm_freq(DEFAULT_ALARM_FREQ);
}

void sound_alarm_freq(uint16_t frequency) {
	if (frequency == 0) return;

	uint32_t period = ALARM_TIMER_CLOCK / (2U * frequency);

	if (period == 0U || period > 65535U) return;

	if (alarm_active) silence_alarm();

	// Configure timer
	__HAL_TIM_SET_AUTORELOAD(&htim7, period - 1U);
	__HAL_TIM_SET_COUNTER(&htim7, 0U);
	htim7.Instance->EGR = TIM_EGR_UG;

	if (HAL_DAC_Start_DMA(&hdac1, ALARM_CHANNEL, waveform, WAVEFORM_SIZE, DAC_ALIGN_12B_R) != HAL_OK) return;

	if (HAL_TIM_Base_Start(&htim7) != HAL_OK) {
		HAL_DAC_Stop_DMA(&hdac1, ALARM_CHANNEL);
		return;
	}

	alarm_active = true;
}

void silence_alarm(void) {
	if (!alarm_active) return;
	HAL_TIM_Base_Stop(&htim7);
	HAL_DAC_Stop_DMA(&hdac1, ALARM_CHANNEL);
	alarm_active = false;
}
