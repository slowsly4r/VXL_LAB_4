/*
 * software_timer.h
 *
 *  Created on: Oct 12, 2025
 *      Author: GIGA
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_CYCLE 10

extern int timer0_flag;
extern int timer1_flag;
extern int timer2_flag;
extern int segLed_flag;
extern int blinkLed_flag;

void setTimer0(int duration);
void setTimer1(int duration);
void setTimer2(int duration);
void setSegLedTimer(int duration);
void setBlinkLedTimer(int duration);
void timerRun();

#endif /* INC_SOFTWARE_TIMER_H_ */
