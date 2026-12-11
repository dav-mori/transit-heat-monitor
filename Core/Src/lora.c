#include "lora.h"
#include "main.h"
#include "cmsis_os2.h"
#include <string.h>

extern SPI_HandleTypeDef hspi1;

#define NSS_GROUP GPIOD
#define NSS_PIN GPIO_PIN_14 // D10
#define RESET_GROUP GPIOF
#define RESET_PIN GPIO_PIN_12 // D8
#define BUSY_GROUP GPIOF
#define BUSY_PIN GPIO_PIN_13 // D7
#define DIO1_GROUP GPIOD
#define DIO1_PIN GPIO_PIN_6 //

#define LORA_FREQ_HZ 915000000UL // US ISM Band
#define TX_POWER 14 // dBm, -9 to 22 range

static osSemaphoreId_t lora_irq_sem = NULL;

// Utility function. Waits for SX1262 to be ready to accept another command
// Times out after 100ms
static bool wait_busy(void) {
	uint32_t t0 = HAL_GetTick();
	while (HAL_GPIO_ReadPin(BUSY_GROUP, BUSY_PIN) == GPIO_PIN_SET) {
		if (HAL_GetTick() - t0 > 100) {
			return false;
		}
	}
	return true;
}

// SPI Data Transaction Command
static bool spi_command(uint8_t *buf, uint16_t len) {
	if (!wait_busy()) return false; // wait for radio
	HAL_GPIO_WritePin(NSS_GROUP, NSS_PIN, GPIO_PIN_RESET); // pull NSS low
	HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(&hspi1, buf, buf, len, 100); // transmit!
	HAL_GPIO_WritePin(NSS_GROUP, NSS_PIN, GPIO_PIN_SET); // pull NSS high
	return (status == HAL_OK);
}

// Short code helper to pass bytes to spi_command
#define CMD(...) spi_command((uint8_t[]){__VA_ARGS__}, sizeof((uint8_t[]){__VA_ARGS__}))

// Get radio's interrupt status register
static uint16_t get_irq(void) {
	uint8_t c[4] = { 0x12, 0x0, 0x0, 0x0 };
	spi_command(c, 4);
	return (uint16_t)((c[2] << 8) | c[3]);
}

// Clear radio's interrupt status register
static void clear_irq(void) {
	CMD(0x02, 0x03, 0xFF);
}

// Blocks until the radio signals an interrupt or timeout occurs
static bool wait_dio1(uint32_t timeout_ms) {
	if (lora_irq_sem == NULL) return false;

	uint32_t ticks = osWaitForever;

	if (timeout_ms != 0U) {
		ticks = (uint32_t)(((uint64_t) timeout_ms * osKernelGetTickFreq() + 999U) / 1000U);
	}

	if (HAL_GPIO_ReadPin(DIO1_GROUP, DIO1_PIN) == GPIO_PIN_SET) {
		return true;
	}

	return osSemaphoreAcquire(lora_irq_sem, ticks) == osOK;
}

static bool prepare_dio1(void) {
	if (lora_irq_sem == NULL) return false;
	clear_irq();
	if (!wait_busy()) return false;

	__HAL_GPIO_EXTI_CLEAR_IT(DIO1_PIN);
	osSemaphoreAcquire(lora_irq_sem, 0U);

	return HAL_GPIO_ReadPin(DIO1_GROUP, DIO1_PIN) == GPIO_PIN_RESET;
}

// Configures preamble, LoRa header mode, payload length, CRC, and IQ
static void set_packet_params(uint8_t len) {
	CMD(0x8C, 0x00, 0x08, 0x00, len, 0x01, 0x00);
}

bool lora_irq_init(void) {
	lora_irq_sem = osSemaphoreNew(1U, 0U, NULL);
	return lora_irq_sem != NULL;
}

bool lora_init(void) {
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	HAL_GPIO_WritePin(NSS_GROUP, NSS_PIN, GPIO_PIN_SET);
	HAL_GPIO_WritePin(RESET_GROUP, RESET_PIN, GPIO_PIN_SET);

	GPIO_InitTypeDef g = {0};
	g.Mode = GPIO_MODE_OUTPUT_PP;
	g.Speed = GPIO_SPEED_FREQ_HIGH;
	g.Pin = NSS_PIN;
	HAL_GPIO_Init(NSS_GROUP, &g);
	g.Pin = RESET_PIN;
	HAL_GPIO_Init(RESET_GROUP, &g);
	g.Mode = GPIO_MODE_INPUT;
	g.Pull = GPIO_NOPULL;
	g.Pin = BUSY_PIN;
	HAL_GPIO_Init(BUSY_GROUP, &g);
	g.Mode = GPIO_MODE_IT_RISING;
	g.Pull = GPIO_PULLDOWN;
	g.Pin = DIO1_PIN;
	HAL_GPIO_Init(DIO1_GROUP, &g);

	// Initiate hardware reset on SX1262
	HAL_GPIO_WritePin(RESET_GROUP, RESET_PIN, GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(RESET_GROUP, RESET_PIN, GPIO_PIN_SET);
	HAL_Delay(10);

	// Enter Standby Mode
	CMD(0x80, 0x00);

	// Read register to confirm behavior; can delete later
	uint8_t r[6] = {0x1D, 0x07, 0x40, 0x0, 0x0, 0x0};
	spi_command(r, 6);
	if (r[4] != 0x14 || r[5] != 0x24) return false;

	// Configure oscillator - 1.8V + 5ms startup
	CMD(0x97, 0x02, 0x00, 0x01, 0x40);

	// Calibrate the radio
	CMD(0x89, 0x7F);
	HAL_Delay(5);

	// Clears any held over error flags
	// Do not remove this please
	CMD(0x07, 0x00, 0x00);

	// Enables RF-switch control
	// Not implemented
	CMD(0x9D, 0x01);

	// Select LoRa modulation
	CMD(0x8A, 0x01);

	// Calibrate for the correct frequency band
	CMD(0x98, 0xE1, 0xE9);
	uint32_t f = (uint32_t)(((uint64_t)LORA_FREQ_HZ << 25) / 32000000);
	CMD(0x86, f >> 24, f >> 16, f >> 8, f);

	// Configure high-power amplifier
	CMD(0x95, 0x04, 0x07, 0x00, 0x01);
	CMD(0x8E, TX_POWER, 0x04);

	// Configure internal buffer address
	CMD(0x8F, 0x00, 0x00);

	// Configure modulation params
	CMD(0x8B, 0x09, 0x04, 0x01, 0x00);
	set_packet_params(255);

	// Configure radio interrupts
	CMD(0x08, 0x02, 0x43, 0x02, 0x43, 0x0, 0x0, 0x0, 0x0);

	return true;
}

bool lora_send(const uint8_t *data, uint8_t len) {
	// Allocate transmission buffer (opcode + offset + msg)
	uint8_t buf[2 + 255];

	// Enter standby mode
	CMD(0x80, 0x00);
	set_packet_params(len);

	// WriteBuffer opcode + buffer
	buf[0] = 0x0E;
	buf[1] = 0x00;

	// Load data into buffer
	memcpy(&buf[2], data, len);

	// Load data into radio
	spi_command(buf, 2 + len);

	// Clear other radio events and transmit
	if (!prepare_dio1()) return false;
	if(!CMD(0x83, 0x00, 0x00, 0x00)) return false;
	bool ok = wait_dio1(5000) && (get_irq() & 0x0001);
	clear_irq();
	if (!ok) CMD(0x80, 0x00);
	return ok;
}

int lora_receive(uint8_t *buf, uint8_t maxlen, uint32_t timeout_ms) {
	// Radio timer counts 15.625 us ticks
	// 0 will make the code block forever use with caution
	uint32_t t = (timeout_ms > 262000) ? 0xFFFFFE : timeout_ms * 64;

	// Enter standby mode
	CMD(0x80, 0x00);
	set_packet_params(255);
	if (!prepare_dio1()) return 0;

	// Begin receiving
	if (!CMD(0x82, t >> 16, t >> 8, t)) return 0;

	if (!wait_dio1(timeout_ms ? timeout_ms + 3000 : 0)) {
		CMD(0x80, 0x00);
		return 0;
	}

	// Error handling
	uint16_t irq = get_irq();
	clear_irq();
	if (irq & 0x0040) return -1; // CRC Error
	if (!(irq & 0x0002)) return 0; // Timeout Error

	// Gets information about received packet
	uint8_t st[4] = {0x13, 0x0, 0x0, 0x0};
	spi_command(st, 4);
	uint8_t len = st[2];
	uint8_t start = st[3];
	if (len > maxlen) return -2; // Truncation error

	// Read values into buffer
	uint8_t rd[3 + 255] = {0x1E, start, 0x0};
	spi_command(rd, 3 + len);
	memcpy(buf, &rd[3], len);
	return len;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin == DIO1_PIN && lora_irq_sem != NULL) {
		osSemaphoreRelease(lora_irq_sem);
	}
}
