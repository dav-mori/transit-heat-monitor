#ifndef LORA_H
#define LORA_H

#include <stdint.h>
#include <stdbool.h>

bool lora_init(void);
bool lora_irq_init(void);
bool lora_send(const uint8_t *data, uint8_t len);
int  lora_receive(uint8_t *buf, uint8_t maxlen, uint32_t timeout_ms);

#endif
