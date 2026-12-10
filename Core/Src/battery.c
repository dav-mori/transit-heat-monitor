#include "battery.h"
#include "main.h"

extern ADC_HandleTypeDef hadc1;

#define ADC_MAX_VALUE 4095U
#define ADC_VREF_MV 3300U
#define BATTERY_DIVIDER 2U

void battery_init(void) {
	HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
}

uint16_t battery_read(void) {
	if (HAL_ADC_Start(&hadc1) != HAL_OK) {
		return UINT16_MAX;
	}

	if (HAL_ADC_PollForConversion(&hadc1, 10U) != HAL_OK) {
		HAL_ADC_Stop(&hadc1);
		return UINT16_MAX;
	}

	uint32_t raw = HAL_ADC_GetValue(&hadc1);

	HAL_ADC_Stop(&hadc1);

	uint32_t voltage_mv = (raw * ADC_VREF_MV * BATTERY_DIVIDER) / ADC_MAX_VALUE;

	return (uint16_t)voltage_mv;
}
