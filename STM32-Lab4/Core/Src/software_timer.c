/*
 * software_timer.c
 *
 *  Created on: Oct 12, 2025
 *      Author: GIGA
 */

#include "main.h"
#include "input_reading.h"
#include "software_timer.h"

//Initialize flag
int timer0_flag = 0;
int timer1_flag = 0;
int timer2_flag = 0;
int segLed_flag = 0;
int blinkLed_flag = 0;

//Initialize counter
int timer0_counter;
int timer1_counter;
int timer2_counter;
int segLed_counter;
int blinkLed_counter;

void setTimer0(int duration) {
	timer0_counter = duration / TIMER_CYCLE;
	timer0_flag = 0;
}

void setTimer1(int duration) {
	timer1_counter = duration / TIMER_CYCLE;
	timer1_flag = 0;
}

void setTimer2(int duration) {
	timer2_counter = duration / TIMER_CYCLE;
	timer2_flag = 0;
}

void setSegLedTimer(int duration) {
	segLed_counter = duration / TIMER_CYCLE;
	segLed_flag = 0;
}

void setBlinkLedTimer(int duration) {
	blinkLed_counter = duration / TIMER_CYCLE;
	blinkLed_flag = 0;
}

void timerRun() {
	if (timer0_counter > 0) {
		timer0_counter--;
		if (timer0_counter == 0) timer0_flag = 1;
	}
	if (timer1_counter > 0) {
		timer1_counter--;
		if (timer1_counter == 0) timer1_flag = 1;
	}
	if (timer2_counter > 0) {
		timer2_counter--;
		if (timer2_counter == 0) timer2_flag = 1;
	}
	if (segLed_counter > 0) {
		segLed_counter--;
		if (segLed_counter == 0) segLed_flag = 1;
	}
	if (blinkLed_counter > 0) {
		blinkLed_counter--;
		if (blinkLed_counter == 0) blinkLed_flag = 1;
	}
}

