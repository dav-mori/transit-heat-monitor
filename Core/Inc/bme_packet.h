#ifndef BME_PACKET_H
#define BME_PACKET_H

#include "stdint.h"
#include <stdbool.h>

#include "cmsis_os.h"

#define BME_QUEUE_SIZE (64)
#define BME_READ_FLAG (1U << 0)

typedef struct {
    uint32_t temp_celcius;
    uint32_t pressure_pascals;
    uint32_t humid_percent;
    bool valid;
    uint32_t timestamp_ms;
} bme_packet_s;

extern osMessageQueueId_t bmeQueueHandle;

/* functions */
bme_packet_s packet_data(uint32_t temp_celcius, uint32_t pressure_pascals, uint32_t humid_percent);
void bme_queue_init(uint8_t queue_size);
bool bme_queue_push(const bme_packet_s* packet);  
bool bme_queue_pop(bme_packet_s* out_packet);

#endif