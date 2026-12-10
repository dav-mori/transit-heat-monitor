#include "sht40.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define SHT40_CMD_RESET 0x94U
#define SHT40_CMD_MEASURE 0xFDU

#define SHT40_TIMEOUT_MS 100U
#define SHT40_MEASURE_MS 10U
#define SHT40_RESET_MS 2U

#define SHT40_CRC_POLYNOMIAL 0x31U
#define SHT40_CRC_INIT 0xFFU

#define SHT40_RAW_MAX 65535U

static uint8_t calculate_crc(const uint8_t *data, uint8_t len) {
	uint8_t crc = SHT40_CRC_INIT;

	for (uint8_t i = 0; i < len; i++) {
		crc ^= data[i];

		for (uint8_t bit = 0; bit < 8; bit++) {
			if (crc & 0x80U) {
				crc = (uint8_t)((crc << 1) ^ SHT40_CRC_POLYNOMIAL);
			} else {
				crc = (uint8_t)(crc << 1);
			}
		}
	}

	return crc;
}

bool sht40_init(void) {
	uint8_t cmd = SHT40_CMD_RESET;

	if (HAL_I2C_Master_Transmit(&hi2c1, SHT40_ADDRESS << 1U, &cmd, 1U, SHT40_TIMEOUT_MS) != HAL_OK) {
		// Error
		return false;
	}

	HAL_Delay(SHT40_RESET_MS);
	return true;
}

bool sht40_read(int32_t *temperature, uint32_t *humidity) {
	if (temperature == NULL || humidity == NULL) return false;

	uint8_t cmd = SHT40_CMD_MEASURE;
	uint8_t buf[6];

	if (HAL_I2C_Master_Transmit(&hi2c1, SHT40_ADDRESS << 1U, &cmd, 1U, SHT40_TIMEOUT_MS) != HAL_OK) return false;
	HAL_Delay(SHT40_MEASURE_MS);

	if (HAL_I2C_Master_Receive(&hi2c1, SHT40_ADDRESS << 1U, buf, sizeof(buf), SHT40_TIMEOUT_MS) != HAL_OK) return false;

	// CRC error handling as per the spec
	if (calculate_crc(&buf[0], 2U) != buf[2]) return false;
	if (calculate_crc(&buf[3], 2U) != buf[5]) return false;

	uint16_t raw_temp = ((uint16_t)buf[0] << 8) | buf[1];
	uint16_t raw_humid = ((uint16_t)buf[3] << 8) | buf[3];

	// Convert values as per spec then clamp humidity
	int32_t temp = -4500 + (int32_t)((17500U * raw_temp) / SHT40_RAW_MAX);
	int32_t humid = -600 + (int32_t)((12500U * raw_humid) / SHT40_RAW_MAX);
	if (humid < 0) humid = 0;
	if (humid > 10000) humid = 10000;

	*temperature = temp;
	*humidity = (uint32_t) humid;

	return true;
}
