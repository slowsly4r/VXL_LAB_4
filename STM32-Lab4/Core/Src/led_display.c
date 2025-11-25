/*
 * led_display.c
 *
 *  Created on: Oct 12, 2025
 *      Author: GIGA
 */

#include "main.h"
#include "led_display.h"

#define NO_OF_7SEGS 4

// Buffer to store number after update 7seg time
static uint8_t numBuffer[NO_OF_7SEGS];

// Buffer to control 7seg enable pins
static uint16_t controll7SegPin[NO_OF_7SEGS] = {EN0_Pin, EN1_Pin, EN2_Pin, EN3_Pin};

static int segLed_index = 0;

void update_all_clock_buffer(uint8_t time1, uint8_t time2) {
	numBuffer[0] = time1 / 10;
	numBuffer[1] = time1 % 10;
	numBuffer[2] = time2 / 10;
	numBuffer[3] = time2 % 10;
}

void update_vertical_clock_buffer(uint8_t time) {
	numBuffer[0] = time / 10;
	numBuffer[1] = time % 10;
}

void update_horizontal_clock_buffer(uint8_t time) {
	numBuffer[2] = time / 10;
	numBuffer[3] = time % 10;
}

void update_vertical_clock_buffer_error_mode(void) {
    numBuffer[0] = 10;
    numBuffer[1] = 11;
}
void ledClear(void) {
	HAL_GPIO_WritePin(GPIOB, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, SET);
}

void display7SEG(int num) {
		/*
		 * TRUTH TABLE
		 *      dp g f e d c b a
		 * 0 => 1 1 0 0 0 0 0 0 => 0xC0
		 * 1 => 1 1 1 1 1 0 0 1 => 0xF9
		 * 2 => 1 1 1 0 0 1 0 0 => 0xA4
		 * 3 => 1 0 1 1 0 0 0 0 => 0xB0
		 * 4 => 1 0 0 1 1 0 0 1 => 0x99
		 * 5 => 1 0 0 1 0 0 1 0 => 0x92
		 * 6 => 1 0 0 0 0 0 1 0 => 0x82
		 * 7 => 1 1 1 1 1 0 0 0 => 0xF8
		 * 8 => 1 0 0 0 0 0 0 0 => 0x80
		 * 9 => 1 0 0 1 0 0 0 0 => 0x90
		 * E => 1 1 0 0 0 1 0 0 => 0x86
		 * R => 0x88
		 * - => 0xBF
		 */
	char ledNum[13] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90, 0x86, 0x88, 0xBF};
	for (int i = 0; i < 7; i++) {
		// Shift GPIO_PIN_0 left by i, right shift so the bit for segment i is in the LSB position
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1 << i, (ledNum[num] >> i) & 1);
	}
}

void update7SEG(int index) {
	ledClear();
	switch (index){
	case 0:
		// Display the first 7 SEG led
		HAL_GPIO_WritePin(GPIOB, controll7SegPin[index], RESET);
		display7SEG(numBuffer[0]);
		break;
	case 1:
		// Display the second 7 SEG led
		HAL_GPIO_WritePin(GPIOB, controll7SegPin[index], RESET);
		display7SEG(numBuffer[1]);
		break;
	case 2:
		// Display the third 7 SEG led
		HAL_GPIO_WritePin(GPIOB, controll7SegPin[index], RESET);
		display7SEG(numBuffer[2]);
		break;
	case 3:
		// Display the fourth 7 SEG led
		HAL_GPIO_WritePin(GPIOB, controll7SegPin[index], RESET);
		display7SEG(numBuffer[3]);
		break;
	default:
		break;
	}
}

void update7SEG_scan(void) {
    update7SEG(segLed_index++);
    if (segLed_index >= 4) segLed_index = 0;
}
