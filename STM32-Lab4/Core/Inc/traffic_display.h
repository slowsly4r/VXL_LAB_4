/*
 * traffic_display.h
 *
 *  Created on: Oct 28, 2025
 *      Author: GIGA
 */
#include "global.h"
#include "main.h"

#ifndef INC_TRAFFIC_DISPLAY_H_
#define INC_TRAFFIC_DISPLAY_H_

extern uint8_t redCounter, amberCounter, greenCounter;
extern uint8_t redTimer, amberTimer, greenTimer;

void traffic_display_init(void);
void traffic_display_load_buffer(void);
void traffic_display_store_buffer(uint8_t index, uint8_t time);
void set_traffic_light_pins(GPIO_PinState r1, GPIO_PinState a1, GPIO_PinState g1,
                            GPIO_PinState r2, GPIO_PinState a2, GPIO_PinState g2);

#endif /* INC_TRAFFIC_DISPLAY_H_ */
