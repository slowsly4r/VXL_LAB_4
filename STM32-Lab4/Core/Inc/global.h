/*
 * fsm_states.h
 *
 *  Created on: Nov 2, 2025
 *      Author: GIGA
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

typedef enum {
    BTN_NONE = 0,
    BTN_SHORT = 1,
    BTN_LONG = 2
} buttonEvent;

typedef enum {
    INIT,
	AUTO_RED_GREEN,
	AUTO_RED_AMBER,
	AUTO_GREEN_RED,
	AUTO_AMBER_RED,
    MANUAL_RED_GREEN,
    MANUAL_RED_AMBER,
    MANUAL_GREEN_RED,
	MANUAL_AMBER_RED,
    SETTING_RED,
    SETTING_AMBER,
    SETTING_GREEN
} systemState;

extern systemState status;

#endif /* INC_GLOBAL_H_ */
