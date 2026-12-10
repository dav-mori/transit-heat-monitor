#ifndef INC_NETWORK_H_
#define INC_NETWORK_H_

#include "protocol.h"

typedef enum {
	COMMAND_IDLE,
	COMMAND_PENDING,
	COMMAND_APPLIED,
	COMMAND_FAILED
} command_status_t;

typedef enum {
	PACKET_UNIDENTIFIABLE,
	PACKET_INVALID,
	PACKET_VALID
} packet_validity_t;

bool network_conn_init(uint8_t address);

bool network_process(packet_t *data);

bool network_report(const data_payload_t *data);

// bool network_set_interval(uint8_t address, uint32_t interval_s);

// command_status_t network_get_command_status(uint8_t address);

#endif
