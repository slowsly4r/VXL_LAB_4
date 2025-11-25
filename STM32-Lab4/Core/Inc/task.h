/*
 * task.h
 *
 *  Created on: Nov 26, 2025
 *      Author: GIGA
 */

#ifndef INC_TASK_H_
#define INC_TASK_H_

#include "main.h"
#include "global.h"
#include "led_display.h"
#include "fsm_manual.h"
#include "fsm_automatic.h"
#include "fsm_setting.h"

void Task_Blink_Led(void);
void Task_7SEG_Scan(void);
void Task_FSM_Run(void);

#endif /* INC_TASK_H_ */
