#ifndef LORA_H
#define LORA_H

#include <stdint.h>
#include <stdbool.h>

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

bool lora_init(void);
bool lora_irq_init(void);
bool lora_send(const uint8_t *data, uint8_t len);
int  lora_receive(uint8_t *buf, uint8_t maxlen, uint32_t timeout_ms);

#endif
