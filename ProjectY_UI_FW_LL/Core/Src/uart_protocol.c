#include "uart_protocol.h"


uint32_t crc32_ieee(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint32_t)data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 1u) ? (crc >> 1) ^ 0xEDB88320u : (crc >> 1);
        }
    }

    return ~crc;
}

void set_command(uint8_t* frame, uart_commands cmd) {
    frame[0] = (uint8_t)cmd;
}
void set_argument(uint8_t* frame, uint8_t arg) {
    frame[1] = arg;
}
void set_data_length(uint8_t* frame, uint16_t len) {
    frame[3] = (uint8_t)(len & 0xFF);
    frame[2] = (uint8_t)((len >> 8) & 0xFF);
}

uint16_t get_data_length(const uint8_t* frame) {
    return (uint16_t)frame[3] | ((uint16_t)frame[2] << 8);
}

uint16_t set_payload(uint8_t* frame, const uint8_t* payload, uint16_t len) {
    set_data_length(frame, len);
    memcpy(&frame[4], payload, len);
    uint32_t crc = crc32_ieee(frame, 4 + len); // CMD + LEN + PAYLOAD
    uint8_t* crc_ptr = &frame[ 4 + len];
    crc_ptr[3] = (uint8_t)(crc & 0xFF);
    crc_ptr[2] = (uint8_t)((crc >> 8) & 0xFF);
    crc_ptr[1] = (uint8_t)((crc >> 16) & 0xFF);
    crc_ptr[0] = (uint8_t)((crc >> 24) & 0xFF);
    return len+UARTP_FRAME_OVERHEAD; //total frame length
}

uint8_t* get_payload(uint8_t* frame) {
    return &frame[4];
}

uint16_t cobs_encode(const uint8_t* frame, uint8_t* encoded_frame) { //returns length of encoded frame
    uint16_t len = get_data_length(frame) + UARTP_FRAME_OVERHEAD;
    const uint8_t* read_ptr = frame;
    encoded_frame[0] = 0x00; //initial code byte
    uint8_t* write_ptr = encoded_frame + 1; // reserve space for first code byte
    uint8_t* code_ptr = encoded_frame; // pointer to current code byte
    uint8_t code = 1;

    for (uint16_t i = 0; i < len; i++) {
        if (read_ptr[i] == COBS_DELIMITER) {
            *code_ptr = code;
            code_ptr = write_ptr++;
            code = 1;
        } else {
            *write_ptr++ = read_ptr[i];
            code++;
            if (code == 0xFF) {
                *code_ptr = code;
                code_ptr = write_ptr++;
                code = 1;
            }
        }
    }
    *code_ptr = code; // write final code byte
    *write_ptr++ = 0x00; // COBS delimiter at end
    return (write_ptr - encoded_frame); //return total length of encoded frame
}
uint16_t deframe_cobs(uint8_t* rx_buffer, uint16_t rx_length, uint8_t* frame) {
    
    return 0;
}

uint16_t cobs_decode_inplace(uint8_t* encoded_frame, uint16_t encoded_length) {
    uint8_t* read_ptr = encoded_frame;
    uint8_t* write_ptr = encoded_frame;
    uint16_t bytes_remaining = encoded_length;

    while (bytes_remaining > 0) {
        uint8_t code = *read_ptr++;
        bytes_remaining--;

        for (uint8_t i = 1; i < code; i++) {
            if (bytes_remaining == 0) {
                return 0; // Error: malformed COBS frame
            }
            *write_ptr++ = *read_ptr++;
            bytes_remaining--;
        }

        if (code < 0xFF && bytes_remaining > 0) {
            *write_ptr++ = COBS_DELIMITER;
        }
    }

    return (write_ptr - encoded_frame); // return length of decoded frame
}