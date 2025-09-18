#pragma once
#include <stdint.h>
#include "omnirevolve/protocol/cmd_ids.h"

#ifdef __cplusplus
extern "C" {
#endif

// UART framing: 0xAA 0x55 TYPE LEN(lo) LEN(hi) PAYLOAD... CRC(hi) CRC(lo)
#define UFR_SYNC0 0xAA
#define UFR_SYNC1 0x55

typedef enum {
    UFR_TYPE_CMD   = 0x01, // ESP32 -> STM32
    UFR_TYPE_RESP  = 0x02, // STM32 -> ESP32
    UFR_TYPE_DEBUG = 0x03  // STM32 -> ESP32 text line
} ufr_type_t;

// Response status for CTRL_RESP
typedef enum {
    RESP_ACK  = 0x00,
    RESP_DONE = 0x01,
    RESP_BUSY = 0x02,
    RESP_INFO = 0x03,
    RESP_ERR  = 0xFF
} resp_status_t;

// Receiver FSM states
typedef enum {
    RX_SYNC0 = 0,
    RX_SYNC1,
    RX_TYPE,
    RX_LEN0,
    RX_LEN1,
    RX_PAYLOAD,
    RX_CRC_HI,
    RX_CRC_LO
} rx_state_t;

typedef struct {
    rx_state_t st;
    uint8_t type;
    uint16_t len;
    uint16_t idx;
    uint16_t crc_calc;
    uint8_t crc_hi;
    uint8_t payload[512]; // big enough for our control packets
} rx_ctx_t;

#ifdef __cplusplus
}
#endif
