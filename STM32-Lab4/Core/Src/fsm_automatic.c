/*
 * fsm_automatic.c
 *
 *  Created on: Nov 25, 2025
 *      Author: GIGA
 */

#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "global.h"
#include "traffic_display.h"
#include "software_timer.h"
#include "input_reading.h"
#include "led_display.h"

void fsm_automatic_run(void) {
    switch (status) {
    case INIT:
        traffic_display_load_buffer();
        status = AUTO_RED_GREEN;
        setTimer0(1000);
        break;
    case AUTO_RED_GREEN:
        set_traffic_light_pins(RESET, SET, SET, SET, SET, RESET);
        update_vertical_clock_buffer(redCounter);
        update_horizontal_clock_buffer(greenCounter);
        if (timer0_flag) {
            redCounter--;
            greenCounter--;
            if (greenCounter <= 0) {
                status = AUTO_RED_AMBER;
                greenCounter = greenTimer;
                amberCounter = amberTimer;
            }
            setTimer0(1000);
        }
        if (get_button_event(0) == BTN_SHORT) { status = SETTING_RED; traffic_display_init(); setTimer2(100); }
        if (get_button_event(1) == BTN_SHORT) { status = MANUAL_RED_GREEN; traffic_display_init(); }
        break;
    case AUTO_RED_AMBER:
        set_traffic_light_pins(RESET, SET, SET, SET, RESET, SET);
        update_vertical_clock_buffer(redCounter);
        update_horizontal_clock_buffer(amberCounter);
        if (timer0_flag) {
            redCounter--;
            amberCounter--;
            if (amberCounter <= 0) {
                status = AUTO_GREEN_RED;
                redCounter = redTimer;
                greenCounter = greenTimer;
            }
            setTimer0(1000);
        }
        if (get_button_event(0) == BTN_SHORT) { status = SETTING_RED; traffic_display_init(); setTimer2(100); }
        if (get_button_event(1) == BTN_SHORT) { status = MANUAL_RED_AMBER; traffic_display_init(); }
        break;
    case AUTO_GREEN_RED:
        set_traffic_light_pins(SET, SET, RESET, RESET, SET, SET);
        update_vertical_clock_buffer(greenCounter);
        update_horizontal_clock_buffer(redCounter);
        if (timer0_flag) {
            greenCounter--;
            redCounter--;
            if (greenCounter <= 0) {
                status = AUTO_AMBER_RED;
                greenCounter = greenTimer;
                amberCounter = amberTimer;
            }
            setTimer0(1000);
        }
        if (get_button_event(0) == BTN_SHORT) { status = SETTING_RED; traffic_display_init(); setTimer2(100); }
        if (get_button_event(1) == BTN_SHORT) { status = MANUAL_GREEN_RED; traffic_display_init(); }
        break;
    case AUTO_AMBER_RED:
        set_traffic_light_pins(SET, RESET, SET, RESET, SET, SET);
        update_vertical_clock_buffer(amberCounter);
        update_horizontal_clock_buffer(redCounter);
        if (timer0_flag) {
            amberCounter--;
            redCounter--;
            if (amberCounter <= 0) {
                status = AUTO_RED_GREEN;
                redCounter = redTimer;
                greenCounter = greenTimer;
            }
            setTimer0(1000);
        }
        if (get_button_event(0) == BTN_SHORT) { status = SETTING_RED; traffic_display_init(); setTimer2(100); }
        if (get_button_event(1) == BTN_SHORT) { status = MANUAL_AMBER_RED; traffic_display_init(); }
        break;
    default:
        break;
    }
}
