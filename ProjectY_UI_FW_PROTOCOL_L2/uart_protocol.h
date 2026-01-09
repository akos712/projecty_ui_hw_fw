#pragma once

#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>



// Logical (decoded) frame layout BEFORE COBS:
// CMD (1B) | LEN (2B, little-endian) | PAYLOAD (LEN B) | CRC32 (4B, little-endian)
//
// Note: PAYLOAD is variable length, so CRC32 is not a normal struct field.
// Treat CRC32 as the 4 bytes located immediately after payload.
#define COBS_DELIMITER 0x00
#define UARTP_MAX_PAYLOAD_SIZE 256
#define UARTP_FRAME_OVERHEAD (1 + 1 + 2 + 4)  // COBS delimiter + CMD + ARG + LEN + CRC32 

typedef enum {
    COBS_DEFRAMER_WAIT_FRAME = 0,  // waiting for start of frame
    COBS_DEFRAMER_IN_FRAME,        // collecting frame bytes
    COBS_DEFRAMER_DROP_FRAME       // dropping bytes until delimiter
} cobs_deframer_state_t;

typedef enum {
    UARTP_CMD_HEARTBEAT      = 0x01,
    UARTP_CMD_UI_UPDATE  = 0x10,  // pots/switches frame
    UARTP_CMD_FW_BEGIN  = 0x20,
    UARTP_CMD_FW_DATA   = 0x21,
    UARTP_CMD_FW_END    = 0x22,
    UARTP_CMD_ACK       = 0x7F,
    UARTP_CMD_NACK      = 0xFF,
    UARTP_CMD_SET_LEDS  = 0x30,
    UARTP_CMD_SET_BPM    = 0x31,
    UARTP_CMD_VERSION   = 0x40,
} uart_commands;

typedef enum {
    LEFT_SWITCH = 0X01,
    RIGHT_SWITCH= 0X02,
    POT_1       = 0X03,
    POT_2       = 0X04,
    POT_3       = 0X05,
    POT_4       = 0X06,
    POT_5       = 0X07,
    POT_6       = 0X08,
    LEFT_FOOTSWITCH = 0X09,
    RIGHT_FOOTSWITCH= 0X0A,
} uart_ui_update_arguments;
void set_argument(uint8_t* frame, uint8_t arg);
// frame represented as a contiguous byte buffer
typedef uint8_t uartp_frame_t[UARTP_MAX_PAYLOAD_SIZE + UARTP_FRAME_OVERHEAD];
typedef uint8_t uartp_tx_buffer_t[UARTP_MAX_PAYLOAD_SIZE + UARTP_FRAME_OVERHEAD + (UARTP_MAX_PAYLOAD_SIZE + UARTP_FRAME_OVERHEAD) / 254 + 1]; //worst case COBS expansion
typedef uint8_t uartp_rx_circular_buffer_t[64];


// CRC and helpers - note mutable frame pointer for functions that modify the buffer
uint32_t crc32_ieee(const uint8_t *data, size_t len);
void set_command(uint8_t* frame, uart_commands cmd);
uint16_t get_data_length(const uint8_t* frame);
uint8_t* get_payload(uint8_t* frame);
uint16_t set_payload(uint8_t* frame, const uint8_t* payload, uint16_t len);
void calculate_and_set_crc(uint8_t* frame);
uint16_t cobs_encode(const uint8_t* frame, uint8_t* encoded_frame) ; //returns length of encoded frame
uint16_t cobs_decode_inplace(uint8_t* encoded_frame, uint16_t encoded_length) ; //returns length of decoded frame

