#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include "uart_protocol.h"
void print_frame(const uint8_t* frame, uint16_t total_length) {
    printf("Frame bytes: ");
    for (uint16_t i = 0; i < total_length; i++) {
        printf("0x%02X ", frame[i]);
    }
    printf("\n");
}

int main(void)
{
    uint8_t buffer[6] = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC };
    uartp_frame_t frame;
    uartp_tx_buffer_t tx_buffer;

    set_command(frame, UARTP_CMD_HEARTBEAT);
    set_argument(frame, 0x42);
    uint16_t frame_length = set_payload(frame, buffer, sizeof(buffer));
    uint16_t encoded_frame_length=cobs_encode(frame, tx_buffer);
    print_frame(frame, frame_length);
    print_frame(tx_buffer, encoded_frame_length);
    uint16_t decoded_frame_length=cobs_decode_inplace(tx_buffer, encoded_frame_length);
    print_frame(tx_buffer, decoded_frame_length); //this should be rxbuffer now
    
    return 0;
}