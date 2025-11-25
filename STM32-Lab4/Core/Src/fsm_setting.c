/*
 * fsm_setting.c
 *
 *  Created on: Nov 25, 2025
 *      Author: GIGA
 */

#include "fsm_setting.h"
#include "main.h"
#include "global.h"
#include "led_display.h"
#include "software_timer.h"
#include "input_reading.h"
#include "traffic_display.h"

static int temp_counter = 0;

void fsm_setting_run(void) {
    buttonEvent btn0_event = get_button_event(0);
    buttonEvent btn1_event = get_button_event(1);
    buttonEvent btn2_event = get_button_event(2);
    switch (status) {
    case SETTING_RED:
        if (timer2_flag) {
            HAL_GPIO_TogglePin(GPIOB, RLED1_Pin | RLED2_Pin);
            HAL_GPIO_WritePin(GPIOB, ALED1_Pin | GLED1_Pin | ALED2_Pin | GLED2_Pin, SET);
            setTimer2(100);
        }
        update_all_clock_buffer(temp_counter, 2);
        if (btn1_event == BTN_SHORT) temp_counter = (temp_counter + 1) % 100;
        else if (btn1_event == BTN_LONG) temp_counter = (temp_counter + 10) % 100;

        if (btn2_event == BTN_SHORT) temp_counter = (temp_counter > 0) ? (temp_counter - 1) : 99;
        else if (btn2_event == BTN_LONG) traffic_display_store_buffer(0, temp_counter);
        if (btn0_event == BTN_SHORT) {
            status = SETTING_AMBER;
            temp_counter = 0;
            traffic_display_init();
            setTimer2(100);
        }
        break;
    case SETTING_AMBER:
        if (timer2_flag) {
            HAL_GPIO_TogglePin(GPIOB, ALED1_Pin | ALED2_Pin);
            HAL_GPIO_WritePin(GPIOB, RLED1_Pin | GLED1_Pin | RLED2_Pin | GLED2_Pin, SET);
            setTimer2(100);
        }
        update_all_clock_buffer(temp_counter, 3);
        if (btn1_event == BTN_SHORT) temp_counter = (temp_counter + 1) % 100;
        else if (btn1_event == BTN_LONG) temp_counter = (temp_counter + 10) % 100;
        if (btn2_event == BTN_SHORT) temp_counter = (temp_counter > 0) ? (temp_counter - 1) : 99;
        else if (btn2_event == BTN_LONG) traffic_display_store_buffer(1, temp_counter);
        if (btn0_event == BTN_SHORT) {
            status = SETTING_GREEN;
            temp_counter = 0;
            traffic_display_init();
            setTimer2(100);
        }
        break;
    case SETTING_GREEN:
        if (timer2_flag) {
            HAL_GPIO_TogglePin(GPIOB, GLED1_Pin | GLED2_Pin);
            HAL_GPIO_WritePin(GPIOB, RLED1_Pin | ALED1_Pin | RLED2_Pin | ALED2_Pin, SET);
            setTimer2(100);
        }
        update_all_clock_buffer(temp_counter, 4);
        if (btn1_event == BTN_SHORT) temp_counter = (temp_counter + 1) % 100;
        else if (btn1_event == BTN_LONG) temp_counter = (temp_counter + 10) % 100;
        if (btn2_event == BTN_SHORT) temp_counter = (temp_counter > 0) ? (temp_counter - 1) : 99;
        else if (btn2_event == BTN_LONG) traffic_display_store_buffer(2, temp_counter);
        if (btn0_event == BTN_SHORT) {
            traffic_display_init();
            status = INIT;
        }
        break;
    default:
        break;
    }
}
