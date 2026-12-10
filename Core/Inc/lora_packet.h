/*
 * lora_packet.h
 *
 *  Created on: Dec 10, 2026
 *      Author: derekmaeshiro
 */

#ifndef INC_LORA_PACKET_H_
#define INC_LORA_PACKET_H_

#include "stdint.h"
#include <stdbool.h>

#include "cmsis_os.h"
#include "protocol.h"

#define LORA_QUEUE_SIZE (64)
#define LORA_RECEIVE_FLAG (1U << 1)

extern osMessageQueueId_t loraQueueHandle;

/* functions */
void lora_queue_init(uint8_t queue_size);
bool lora_queue_push(const packet_t* packet);
bool lora_queue_pop(packet_t* out_packet);


#endif /* INC_LORA_PACKET_H_ */
