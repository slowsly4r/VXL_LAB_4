/*
 * input_reading.h
 *
 *  Created on: Oct 12, 2025
 *      Author: GIGA
 */

#include "main.h"
#include "global.h"

#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

void button_reading_init(void);
void button_reading(void);
unsigned char is_button_pressed(uint8_t index);
unsigned char is_button_pressed_1s(uint8_t index);
buttonEvent get_button_event(uint8_t idx);

#endif /* INC_INPUT_READING_H_ */
