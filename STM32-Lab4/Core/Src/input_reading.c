/*
 * input_reading.c
 *
 *  Created on: Oct 12, 2025
 *      Author: GIGA
 */

#include "main.h"
#include "global.h"
#include "input_reading.h"

// we aim to work with more than one button
#define NO_OF_BUTTONS 		3

#define DURATION_FOR_AUTO_INCREASING 100
#define BUTTON_IS_PRESSED 	GPIO_PIN_RESET
#define BUTTON_IS_RELEASED 	GPIO_PIN_SET

static uint16_t buttonPin[NO_OF_BUTTONS] = {BUTTON0_Pin, BUTTON1_Pin, BUTTON2_Pin};

// the buffer that the final result is stored after debouncing
static GPIO_PinState buttonBuffer[NO_OF_BUTTONS];

// we define three buffers for debouncing
static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer3[NO_OF_BUTTONS];

// we define a flag for a button pressed more than 2 seconds .
static uint8_t flagForButtonPress1s [NO_OF_BUTTONS];
// we define counter for automatically increasing the value
// after the button is pressed more than 1 second .
static uint16_t counterForButtonPress1s [NO_OF_BUTTONS];

static uint8_t btn_flag[3] = {0,0,0};
static uint8_t btn_long_flag[3] = {0,0,0};

// we define function for initializing all buffers to the released state
void button_reading_init(void) {
	for (int i = 0; i < NO_OF_BUTTONS; i++) {
		debounceButtonBuffer1[i] = BUTTON_IS_RELEASED;
		debounceButtonBuffer2[i] = BUTTON_IS_RELEASED;
		debounceButtonBuffer3[i] = BUTTON_IS_RELEASED;
		buttonBuffer[i] = BUTTON_IS_RELEASED;
        counterForButtonPress1s[i] = DURATION_FOR_AUTO_INCREASING;
        flagForButtonPress1s[i] = 0;
	}
}

void button_reading(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
    	debounceButtonBuffer3[i] = debounceButtonBuffer2[i];
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];
        debounceButtonBuffer1[i] = HAL_GPIO_ReadPin(GPIOB, buttonPin[i]);
        if ((debounceButtonBuffer1[i] == debounceButtonBuffer2[i]) && (debounceButtonBuffer2[i] == debounceButtonBuffer3[i]))
            buttonBuffer[i] = debounceButtonBuffer1[i];
        if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
            if (counterForButtonPress1s[i] <= 0) {
                flagForButtonPress1s[i] = 1;
            } else {
                counterForButtonPress1s[i]--;
            }
        } else {
            counterForButtonPress1s[i] = DURATION_FOR_AUTO_INCREASING;
            flagForButtonPress1s[i] = 0;
        }
    }
}

unsigned char is_button_pressed(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0;
    return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}

unsigned char is_button_pressed_1s(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0;
    return (flagForButtonPress1s[index] == 1);
}

buttonEvent get_button_event(uint8_t idx) {
    if (idx >= 3) return BTN_NONE;
    if (is_button_pressed_1s(idx)) {
        if (!btn_long_flag[idx]) {
            btn_long_flag[idx] = 1;
            btn_flag[idx] = 0;
            return BTN_LONG;
        }
        return BTN_NONE;
    }
    if (is_button_pressed(idx)) {
        if (!btn_flag[idx]) btn_flag[idx] = 1;
        return BTN_NONE;
    }
    if (btn_flag[idx] && !btn_long_flag[idx]) {
        btn_flag[idx] = 0;
        return BTN_SHORT;
    }
    if (btn_long_flag[idx]) btn_long_flag[idx] = 0;
    return BTN_NONE;
}
