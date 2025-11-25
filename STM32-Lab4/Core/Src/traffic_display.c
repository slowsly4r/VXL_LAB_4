/*
 * traffic_display.c
 *
 *  Created on: Oct 28, 2025
 *      Author: GIGA
 */

#include "fsm_manual.h"
#include "main.h"
#include "traffic_display.h"
#include "led_display.h"
#include "software_timer.h"

#define NO_OF_LEDS 3
#define RED 0
#define AMBER 1
#define GREEN 2

static uint8_t LEDTimerBuffer[NO_OF_LEDS];
uint8_t redCounter, amberCounter, greenCounter;
uint8_t redTimer, amberTimer, greenTimer;

void traffic_display_init(void) {
    HAL_GPIO_WritePin(GPIOB, RLED1_Pin | ALED1_Pin | GLED1_Pin | RLED2_Pin | ALED2_Pin | GLED2_Pin, SET);
}

void traffic_display_load_buffer(void) {
    redTimer = LEDTimerBuffer[RED];
    amberTimer = LEDTimerBuffer[AMBER];
    greenTimer = LEDTimerBuffer[GREEN];
    redCounter = redTimer;
    amberCounter = amberTimer;
    greenCounter = greenTimer;
}

void traffic_display_store_buffer(uint8_t index, uint8_t time) {
    LEDTimerBuffer[index] = time;
}

void set_traffic_light_pins(GPIO_PinState r1, GPIO_PinState a1, GPIO_PinState g1,
                            GPIO_PinState r2, GPIO_PinState a2, GPIO_PinState g2) {
    HAL_GPIO_WritePin(GPIOB, RLED1_Pin, r1);
    HAL_GPIO_WritePin(GPIOB, ALED1_Pin, a1);
    HAL_GPIO_WritePin(GPIOB, GLED1_Pin, g1);
    HAL_GPIO_WritePin(GPIOB, RLED2_Pin, r2);
    HAL_GPIO_WritePin(GPIOB, ALED2_Pin, a2);
    HAL_GPIO_WritePin(GPIOB, GLED2_Pin, g2);
}
