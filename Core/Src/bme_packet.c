#include "bme_packet.h"

#define HUMID_LOW_BOUND 0
#define HUMID_TOP_BOUND 100000
#define TEMP_LOW_BOUND 4294963296 // -40 degrees Celcius
#define TEMP_TOP_BOUND 8500 // 85 degrees Celcius
#define PRESSURE_LOW_BOUND 30000
#define PRESSURE_TOP_BOUND 120000

#define MAX_VALUE 4294967295

osMessageQueueId_t bmeQueueHandle = NULL;

static bool humid_legit(uint32_t humid_percent) {
    return (humid_percent >= 0) && (humid_percent <= 100000);
}

static bool temp_legit(uint32_t temp_celcius) {
    return ((temp_celcius >= TEMP_LOW_BOUND) && (temp_celcius <= MAX_VALUE)) && 
           ((temp_celcius >= 0) && (temp_celcius <= TEMP_TOP_BOUND));
}

static bool pressure_legit(uint32_t pressure_pascals) {
    return (pressure_pascals >= PRESSURE_LOW_BOUND) && (pressure_pascals <= PRESSURE_TOP_BOUND);
}

bme_packet_s packet_data(uint32_t temp_celcius, uint32_t pressure_pascals, uint32_t humid_percent) {
    bme_packet_s packet;
    packet.humid_percent = humid_percent;
    packet.temp_celcius = temp_celcius;
    packet.pressure_pascals = pressure_pascals;
    packet.timestamp_ms = osKernelGetTickCount();
    packet.valid = humid_legit(humid_percent) && temp_legit(temp_celcius) && pressure_legit(pressure_pascals);

    return packet;
}

void bme_queue_init(uint8_t queue_size) {
    bmeQueueHandle = osMessageQueueNew(queue_size, sizeof(bme_packet_s), NULL);
}

bool bme_queue_push(const bme_packet_s* packet) {
    if (bmeQueueHandle == NULL || packet == NULL) {
        return false;   
    }

    return (osMessageQueuePut(bmeQueueHandle, packet, 0U, osWaitForever) == osOK);
}

bool bme_queue_pop(bme_packet_s* out_packet) {
    if (bmeQueueHandle == NULL || out_packet == NULL) {
        return false;
    }

    uint8_t prio = 0U;
    osStatus_t status = osMessageQueueGet(bmeQueueHandle, out_packet, &prio, osWaitForever);
    return (status == osOK);
}