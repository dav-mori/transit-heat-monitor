#include "network.h"
#include "lora.h"
#include "main.h"

#include <string.h>

#define RX_TIMEOUT_MS 1000
#define ACK_TIMEOUT_MS 500
#define RESPONSE_DELAY_MS 10
#define MAX_ATTEMPTS 3
#define RETRY_DELAY_MS 100
#define NUM_ADDRESSES 255

static uint8_t local_address = ADDR_BROADCAST;
static uint16_t tx_seq = 0;

// Base Station State Code
typedef struct {
	bool data_received;
	uint16_t last_data_seq;
	uint32_t last_seen_ms;

	uint32_t tranmissions_received;
	data_payload_t latest;
} network_state_t;

// Base Station Sensor Station Tracking
static network_state_t stations[NUM_ADDRESSES];

// Helper functions
static bool am_i_base(void) {
	return local_address == ADDR_BASE;
}

static bool am_i_sensor(void) {
	return local_address != ADDR_BASE && local_address != ADDR_BROADCAST;;
}

static bool is_base(uint8_t address) {
	return address == ADDR_BASE;
}

static bool is_sensor(uint8_t address) {
	return address != ADDR_BASE && address != ADDR_BROADCAST;
}

// Register device on network to enable sending
// address param = intended address for this device
bool network_conn_init(uint8_t address) {
	if (address == ADDR_BROADCAST) return false;

	local_address = address;
	tx_seq = 0;

	memset(stations, 0, sizeof(stations));
	return true;
}

// Creates a packet w/ given destination & type with current network settings
static packet_t create_packet(uint8_t dst, uint8_t type) {
	packet_t pkt = {0};
	pkt.version = PROTOCOL_VERSION;
	pkt.src = local_address;
	pkt.dst = dst;
	pkt.type = type;
	pkt.seq = tx_seq++;
	return pkt;
}

// Pushes out a packet over LoRa
static bool send_packet(const packet_t *packet) {
	uint8_t buf[MAX_PACKET_SIZE];
	size_t len = protocol_encode(packet, buf, sizeof(buf));
	if (len == 0) return false;
	return lora_send(buf, (uint8_t) len);
}

// Creates and pushes out an ACK/NACK packet over LoRa
static bool send_reply(uint8_t dst, uint16_t ref_seq, bool accepted) {
	packet_t pkt = create_packet(dst, accepted ? PACKET_ACK : PACKET_NACK);
	if (accepted) {
		pkt.ack.ack_seq = ref_seq;
	} else {
		pkt.nack.nack_seq = ref_seq;
	}
	HAL_Delay(RESPONSE_DELAY_MS);
	return send_packet(&pkt);
}

// Receives packet over LoRa
// Pushes out packet over LoRa
// Blocking
static packet_validity_t receive_packet(packet_t *pkt, uint32_t timeout_ms) {
	uint8_t buf[MAX_PACKET_SIZE];
	*pkt = (packet_t){0};
	int len = lora_receive(buf, sizeof(buf), timeout_ms);

	if (len <= 0) return PACKET_UNIDENTIFIABLE;

	bool packet_is_valid = protocol_decode(buf, (size_t)len, pkt);

	if (pkt->version != PROTOCOL_VERSION || pkt->dst != local_address) return PACKET_UNIDENTIFIABLE;

	if (am_i_base()) {
		if (!is_sensor(pkt->src)) return PACKET_UNIDENTIFIABLE;
	} else {
		if (pkt->src != ADDR_BASE) return PACKET_UNIDENTIFIABLE;
	}

	return packet_is_valid ? PACKET_VALID : PACKET_INVALID;
}

// Network Process (Grab packet and return if data)
// Core network loop for base station
// Blocking
bool network_process(packet_t *data) {
	if (!am_i_base() || data == NULL) return false;

	packet_t pkt;

	packet_validity_t result = receive_packet(&pkt, RX_TIMEOUT_MS);

	if (result == PACKET_UNIDENTIFIABLE) return false;

	if (pkt.type != PACKET_DATA) return false;

	if (result == PACKET_INVALID) {
		send_reply(pkt.src, pkt.seq, false);
		return false;
	}

	network_state_t *state = &stations[pkt.src];

	bool duplicate = state->data_received && state->last_data_seq == pkt.seq;

	if (!duplicate) {
		state->data_received = true;
		state->last_data_seq = pkt.seq;

		*data = pkt;
	}

	send_reply(pkt.src, pkt.seq, true);
	return !duplicate;
}

// Network Report (Push data out to base station)
// Core network loop for sensor station
bool network_report(const data_payload_t *data) {
	if (!am_i_sensor() || data == NULL) return false;

	packet_t pkt = create_packet(ADDR_BASE, PACKET_DATA);
	pkt.data = *data;

	uint8_t retries = MAX_ATTEMPTS;
	while (retries > 0) {
		bool status = send_packet(&pkt);

		if (status == true) {
			// Wait for ACK
			return true;
		}

		retries = retries - 1;
		if (retries > 0) {
			HAL_Delay(RETRY_DELAY_MS);
		}
	}

	return false;
}
