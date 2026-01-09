#pragma once

#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include "main.h"
#include "stm32c0xx_ll_dma.h"

#define STABLE_SAMPLES  10u // number of consecutive samples required to confirm switch state change

#define LEFT_SWITCH_A_GPIO_Port GPIOA
#define LEFT_SWITCH_A_Pin LL_GPIO_PIN_4
#define LEFT_SWITCH_B_GPIO_Port GPIOA
#define LEFT_SWITCH_B_Pin LL_GPIO_PIN_3
#define RIGHT_SWITCH_A_GPIO_Port GPIOB
#define RIGHT_SWITCH_A_Pin LL_GPIO_PIN_0
#define RIGHT_SWITCH_B_GPIO_Port GPIOB
#define RIGHT_SWITCH_B_Pin LL_GPIO_PIN_1
#define LEFT_FOOTSWITCH_GPIO_Port GPIOB
#define LEFT_FOOTSWITCH_Pin LL_GPIO_PIN_4
#define RIGHT_FOOTSWITCH_GPIO_Port GPIOA
#define RIGHT_FOOTSWITCH_Pin LL_GPIO_PIN_11
#define LEFT_LED_GPIO_Port GPIOB
#define LEFT_LED_Pin LL_GPIO_PIN_6
#define RIGHT_LED_GPIO_Port GPIOA
#define RIGHT_LED_Pin LL_GPIO_PIN_8 

#define POT_COUNT 6
static const uint8_t pot_adc_index[POT_COUNT] = { 3, 2, 1, 4, 0, 5 };
// ---- Adaptive 1-pole filter tuning ----
// err threshold in ADC counts (12-bit counts). Above this => fast response.
#define POT_MOVE_THRESH_COUNTS   12

// k in Q15 (0..32767). Bigger = faster (less smoothing).
#define POT_K_FAST_Q15           12000   // ~0.366
#define POT_K_SLOW_Q15           1200    // ~0.0366

// Optional: "snap-to" deadband on output (post-filter), in counts.
// Set to 0 to disable.
#define POT_OUTPUT_DEADBAND      3

// Filter state: store y in Q16 for good behavior (prevents integer IIR weirdness)
typedef struct {
    int32_t y_q16[POT_COUNT];
    uint8_t inited;
    uint16_t last_out[POT_COUNT]; // for optional output deadband
} pots_1pole_adapt_t;


typedef enum {
    LEFT_LED = 0X01,
    RIGHT_LED= 0X02,
} ui_outputs;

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
} ui_inputs;

void ui_read_switch(ui_inputs input, volatile uint8_t* switch_output);
void write_led(ui_outputs output, uint8_t state);

void pots_1pole_adapt_init_from_dma(pots_1pole_adapt_t *s, const uint16_t adc_dma_buf[]);
void pots_1pole_adapt_step_from_dma(pots_1pole_adapt_t *s, const uint16_t adc_dma_buf[], uint16_t pot_out[POT_COUNT]);
