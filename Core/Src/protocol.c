#include "protocol.h"

// Byte order helper functions
static void write_u16(uint8_t *buf, uint16_t value) {
	buf[0] = (uint8_t) value;
	buf[1] = (uint8_t) (value >> 8);
}

static void write_u32(uint8_t *buf, uint32_t value) {
	buf[0] = (uint8_t) value;
	buf[1] = (uint8_t) (value >> 8);
	buf[2] = (uint8_t) (value >> 16);
	buf[3] = (uint8_t) (value >> 24);
}

static uint16_t read_u16(const uint8_t *buf) {
	return (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
}

static uint32_t read_u32(const uint8_t *buf) {
	return (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
}

static int16_t read_i16(const uint8_t *buf) {
	uint16_t raw = read_u16(buf);
	if (raw & 0x8000) return (int16_t)((int32_t)raw - 65536);
	return (int16_t) raw;
}

static int32_t read_i32(const uint8_t *buf) {
	uint32_t raw = read_u32(buf);
	if (raw > INT32_MAX) return (int32_t)((int64_t)raw - 4294967296LL);
	return (int32_t)raw;
}

static size_t packet_size(uint8_t type) {
	switch(type) {
		case PACKET_DATA:
			return PACKET_DATA_SIZE;
		case PACKET_COMMAND:
			return PACKET_COMMAND_SIZE;
		case PACKET_ACK:
			return PACKET_ACK_SIZE;
		case PACKET_NACK:
			return PACKET_NACK_SIZE;
		default:
			return 0;
	}
}

static bool validate_payload(const packet_t *pkt) {
	switch (pkt->type) {
		case PACKET_DATA:
			return pkt->data.humidity <= 10000 || pkt->data.humidity == UINT32_MAX;
		case PACKET_COMMAND:
			return pkt->command.command_id == COMMAND_SET_INTERVAL && pkt->command.interval_s > 0;
		case PACKET_ACK:
		case PACKET_NACK:
			return true;
		default:
			return false;
	}
}

size_t protocol_encode(const packet_t *pkt, uint8_t *buf, size_t capacity) {
	if (pkt == NULL || buf == NULL) return 0;

	size_t len = packet_size(pkt->type);

	if (len == 0 || len > capacity) return 0;

	if (!validate_payload(pkt)) return 0;

	// Common header
	buf[0] = PROTOCOL_VERSION;
	buf[1] = pkt->src;
	buf[2] = pkt->dst;
	buf[3] = pkt->type;
	write_u16(&buf[4], pkt->seq);

	switch (pkt->type) {
		case PACKET_DATA:
			write_u32(&buf[6], (uint32_t)pkt->data.temperature);
			write_u32(&buf[10], (uint32_t)pkt->data.humidity);
			write_u16(&buf[14], pkt->data.battery);
			write_u32(&buf[16], pkt->data.pressure);
			break;
		case PACKET_COMMAND:
			write_u16(&buf[6], pkt->command.ack_seq);
			buf[8] = pkt->command.command_id;
			write_u32(&buf[9], pkt->command.interval_s);
			break;
		case PACKET_ACK:
			write_u16(&buf[6], pkt->ack.ack_seq);
			break;
		case PACKET_NACK:
			write_u16(&buf[6], pkt->nack.nack_seq);
			break;
	}

	return len;
}

bool protocol_decode(const uint8_t *buf, size_t len, packet_t *pkt) {
	if (buf == NULL || pkt == NULL) return false;
	if (len < HEADER_SIZE || len > MAX_PACKET_SIZE) return false;
	if (buf[0] != PROTOCOL_VERSION) return false;

	packet_t decoded = {0};

	// Common header
	decoded.version = buf[0];
	decoded.src = buf[1];
	decoded.dst = buf[2];
	decoded.type = buf[3];
	decoded.seq = read_u16(&buf[4]);
	decoded.payload_len = (uint8_t)(len - HEADER_SIZE);

	size_t expected = packet_size(buf[3]);
	if (expected == 0 || len != expected) return false;

	switch (decoded.type) {
		case PACKET_DATA:
			decoded.data.temperature = read_i32(&buf[6]);
			decoded.data.humidity = read_u32(&buf[10]);
			decoded.data.battery = read_u16(&buf[14]);
			decoded.data.pressure = read_u32(&buf[16]);
			break;
		case PACKET_COMMAND:
			decoded.command.ack_seq = read_u16(&buf[6]);
			decoded.command.command_id = buf[8];
			decoded.command.interval_s = read_u32(&buf[9]);
			break;
		case PACKET_ACK:
			decoded.ack.ack_seq = read_u16(&buf[6]);
			break;
		case PACKET_NACK:
			decoded.nack.nack_seq = read_u16(&buf[6]);
			break;
	}

	if (!validate_payload(&decoded)) return false;
	*pkt = decoded;
	return true;
}

