/*
 * fsm_manual.c
 *
 *  Created on: Nov 1, 2025
 *      Author: GIGA
 */

#include "fsm_manual.h"
#include "main.h"
#include "global.h"
#include "software_timer.h"
#include "input_reading.h"
#include "traffic_display.h"

void fsm_manual_run(void) {
    switch (status) {
    case MANUAL_RED_GREEN:
        set_traffic_light_pins(RESET, SET, SET, SET, SET, RESET);
        if (get_button_event(0) == BTN_SHORT) status = MANUAL_RED_AMBER;
        if (get_button_event(1) == BTN_SHORT) status = MANUAL_GREEN_RED;
        if (get_button_event(2) == BTN_SHORT) {
            status = AUTO_RED_GREEN;
            traffic_display_load_buffer();
            setTimer0(1000);
        }
        break;
    case MANUAL_RED_AMBER:
        set_traffic_light_pins(RESET, SET, SET, SET, RESET, SET);
        if (get_button_event(0) == BTN_SHORT) status = MANUAL_GREEN_RED;
        if (get_button_event(1) == BTN_SHORT) status = MANUAL_AMBER_RED;
        if (get_button_event(2) == BTN_SHORT) {
            status = AUTO_RED_AMBER;
            redCounter = amberTimer;
            amberCounter = amberTimer;
            setTimer0(1000);
        }
        break;
    case MANUAL_GREEN_RED:
        set_traffic_light_pins(SET, SET, RESET, RESET, SET, SET);
        if (get_button_event(0) == BTN_SHORT) status = MANUAL_AMBER_RED;
        if (get_button_event(1) == BTN_SHORT) status = MANUAL_RED_GREEN;
        if (get_button_event(2) == BTN_SHORT) {
            status = AUTO_GREEN_RED;
            traffic_display_load_buffer();
            setTimer0(1000);
        }
        break;
    case MANUAL_AMBER_RED:
        set_traffic_light_pins(SET, RESET, SET, RESET, SET, SET);
        if (get_button_event(0) == BTN_SHORT) status = MANUAL_RED_GREEN;
        if (get_button_event(1) == BTN_SHORT) status = MANUAL_RED_AMBER;
        if (get_button_event(2) == BTN_SHORT) {
            status = AUTO_AMBER_RED;
            amberCounter = amberTimer;
            redCounter = amberTimer;
            setTimer0(1000);
        }
        break;
    default:
        break;
    }
}
