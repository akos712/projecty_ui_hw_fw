#include "projecty_ui.h"
#include <stdint.h>
#include "uart_protocol.h"

static inline uint8_t ui_encode_3pos(uint8_t a_raw, uint8_t b_raw)
{
    //uint8_t a = (a_raw == 0u) ? 1u : 0u;
    //uint8_t b = (b_raw == 0u) ? 1u : 0u;
    uint8_t a = a_raw;
    uint8_t b = b_raw;
    if (a && !b) return 1u;
    if (!a && b) return 2u;
    if (!a && !b) return 0u;
    return 3u; // invalid
}

void ui_read_switch(ui_inputs input, volatile uint8_t* switch_output){
    uint8_t a_raw, b_raw;
    switch(input){
        case LEFT_SWITCH:
            a_raw = LL_GPIO_IsInputPinSet(LEFT_SWITCH_A_GPIO_Port, LEFT_SWITCH_A_Pin);
            b_raw = LL_GPIO_IsInputPinSet(LEFT_SWITCH_B_GPIO_Port, LEFT_SWITCH_B_Pin);
            *switch_output = ui_encode_3pos(a_raw, b_raw);
            break;
        case RIGHT_SWITCH:
            a_raw = LL_GPIO_IsInputPinSet(RIGHT_SWITCH_A_GPIO_Port, RIGHT_SWITCH_A_Pin);
            b_raw = LL_GPIO_IsInputPinSet(RIGHT_SWITCH_B_GPIO_Port, RIGHT_SWITCH_B_Pin);
            *switch_output = ui_encode_3pos(a_raw, b_raw);
            break;
        case LEFT_FOOTSWITCH:
            *switch_output = LL_GPIO_IsInputPinSet(LEFT_FOOTSWITCH_GPIO_Port, LEFT_FOOTSWITCH_Pin);
            break;
        case RIGHT_FOOTSWITCH:
            *switch_output = LL_GPIO_IsInputPinSet(RIGHT_FOOTSWITCH_GPIO_Port, RIGHT_FOOTSWITCH_Pin);
            break;
        default:
            break;
    }
}

void write_led(ui_outputs output, uint8_t state){
    switch(output){
        case LEFT_LED:
            if(state){
                LL_GPIO_ResetOutputPin(LEFT_LED_GPIO_Port, LEFT_LED_Pin);
            } else {
                LL_GPIO_SetOutputPin(LEFT_LED_GPIO_Port, LEFT_LED_Pin);
            }
            break;
        case RIGHT_LED:
            if(state){
                LL_GPIO_ResetOutputPin(RIGHT_LED_GPIO_Port, RIGHT_LED_Pin);
            } else {
                LL_GPIO_SetOutputPin(RIGHT_LED_GPIO_Port, RIGHT_LED_Pin);
            }
            break;
        default:
            break;
    }
}


static inline int32_t iabs32(int32_t x) { return (x < 0) ? -x : x; }

void pots_1pole_adapt_init_from_dma(pots_1pole_adapt_t *s, const uint16_t adc_dma_buf[])
{
    for (uint32_t p = 0; p < POT_COUNT; p++) {
        uint16_t x = adc_dma_buf[ pot_adc_index[p] ];
        s->y_q16[p] = ((int32_t)x) << 16;
        s->last_out[p] = x;
    }
    s->inited = 1;
}

// Call this each time a fresh ADC frame is in adc_dma_buf[] (e.g., DMA TC IRQ or main loop)
void pots_1pole_adapt_step_from_dma(pots_1pole_adapt_t *s, const uint16_t adc_dma_buf[], uint16_t pot_out[POT_COUNT])
{
    if (!s->inited) {
        pots_1pole_adapt_init_from_dma(s, adc_dma_buf);
        for (uint32_t p = 0; p < POT_COUNT; p++) pot_out[p] = s->last_out[p];
        return;
    }

    const int32_t thresh_q16 = ((int32_t)POT_MOVE_THRESH_COUNTS) << 16;

    for (uint32_t p = 0; p < POT_COUNT; p++) {
        const uint16_t x = adc_dma_buf[ pot_adc_index[p] ];
        const int32_t x_q16 = ((int32_t)x) << 16;

        const int32_t err_q16 = x_q16 - s->y_q16[p];
        const int32_t k_q15   = (iabs32(err_q16) > thresh_q16) ? POT_K_FAST_Q15 : POT_K_SLOW_Q15;

        // y += k*(x - y)
        s->y_q16[p] += (int32_t)(((int64_t)k_q15 * (int64_t)err_q16) >> 15);

        uint16_t y = (uint16_t)(s->y_q16[p] >> 16);

#if POT_OUTPUT_DEADBAND > 0
        int32_t d = (int32_t)y - (int32_t)s->last_out[p];
        if (iabs32(d) < (int32_t)POT_OUTPUT_DEADBAND) {
            y = s->last_out[p];
        } else {
            s->last_out[p] = y;
        }
#else
        s->last_out[p] = y;
#endif

        pot_out[p] = y;
    }
}