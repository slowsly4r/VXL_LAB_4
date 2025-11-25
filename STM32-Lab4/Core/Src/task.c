/*
 * task.c
 *
 *  Created on: Nov 26, 2025
 *      Author: GIGA
 */

#include "task.h"

void Task_Blink_Led(void) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_12);
}

void Task_7SEG_Scan(void) {
    if (status != MANUAL_RED_GREEN && status != MANUAL_RED_AMBER && status != MANUAL_GREEN_RED && status != MANUAL_AMBER_RED)
        update7SEG_scan();
    else HAL_GPIO_WritePin(GPIOB, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
}

void Task_FSM_Run(void) {
    fsm_automatic_run();
    fsm_manual_run();
    fsm_setting_run();
}
