#ifndef INC_PROTOCOL_H_
#define INC_PROTOCOL_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define PROTOCOL_VERSION 0x02
#define HEADER_SIZE 6
#define MAX_PACKET_SIZE 255
#define MAX_PAYLOAD_SiZE (MAX_PACKET_SIZE - HEADER_SIZE)

#define ADDR_BASE 0x00
#define ADDR_BROADCAST 0xFF

#define PACKET_DATA_SIZE 20
#define PACKET_COMMAND_SIZE 13
#define PACKET_ACK_SIZE 8
#define PACKET_NACK_SIZE 8

typedef enum {
	PACKET_DATA = 0x01,
	PACKET_COMMAND = 0x02,
	PACKET_ACK = 0x03,
	PACKET_NACK = 0x04
} packet_type_t;

typedef enum {
	COMMAND_SET_INTERVAL = 0x01
} command_id_t;

typedef struct {
	int32_t temperature;
	uint32_t humidity;
	uint16_t battery;
	uint32_t pressure;
} data_payload_t;

typedef struct {
	uint16_t ack_seq;
	uint8_t command_id;
	uint32_t interval_s;
} command_payload_t;

typedef struct {
	uint16_t ack_seq;
} ack_payload_t;

typedef struct {
	uint16_t nack_seq;
} nack_payload_t;

typedef struct {
	uint8_t version;
	uint8_t src;
	uint8_t dst;
	uint8_t type;
	uint16_t seq;

	union {
		data_payload_t data;
		command_payload_t command;
		ack_payload_t ack;
		nack_payload_t nack;
	};

	uint8_t payload_len;
} packet_t;

size_t protocol_encode(const packet_t *pkt, uint8_t *buf, size_t capacity);

bool protocol_decode(const uint8_t *buf, size_t len, packet_t *pkt);

#endif
