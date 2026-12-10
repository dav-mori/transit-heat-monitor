/*
 * lora_packet.c
 *
 *  Created on: Dec 10, 2026
 *      Author: derekmaeshiro
 */

#include "lora_packet.h"

osMessageQueueId_t loraQueueHandle = NULL;

void lora_queue_init(uint8_t queue_size) {
    loraQueueHandle = osMessageQueueNew(queue_size, sizeof(packet_t), NULL);
}

bool lora_queue_push(const packet_t* packet) {
    if (loraQueueHandle == NULL || packet == NULL) {
        return false;
    }

    return (osMessageQueuePut(loraQueueHandle, packet, 0U, osWaitForever) == osOK);
}

bool lora_queue_pop(packet_t* out_packet) {
    if (loraQueueHandle == NULL || out_packet == NULL) {
        return false;
    }

    uint8_t prio = 0U;
    osStatus_t status = osMessageQueueGet(loraQueueHandle, out_packet, &prio, osWaitForever);
    return (status == osOK);
}
