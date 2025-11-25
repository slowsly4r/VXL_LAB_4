/*
 * led_display.h
 *
 *  Created on: Oct 12, 2025
 *      Author: GIGA
 */

#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

void update_all_clock_buffer(uint8_t time1, uint8_t time2);
void update_vertical_clock_buffer(uint8_t time);
void update_horizontal_clock_buffer(uint8_t time);
void update_vertical_clock_buffer_error_mode(void);
void ledClear(void);
void display7SEG(int num);
void update7SEG(int index);
void update7SEG_scan(void);

#endif /* INC_LED_DISPLAY_H_ */
