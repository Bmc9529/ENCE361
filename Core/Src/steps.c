/*
 * steps.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "buzzer.h" //Controls the buzzer
#include "steps.h"

#define MAX_GOAL 15000
#define MIN_GOAL 500

// default values
static uint16_t step_goal = 1000;
static uint16_t current_steps = 0;

// Setter Functions
void set_step_goal(uint16_t steps) {
	if (steps < MIN_GOAL) {
		step_goal = MIN_GOAL;
	} else if (steps > MAX_GOAL) {
		step_goal = MAX_GOAL;
	} else {
		step_goal = steps;
	}
}
// Handling for setting current steps and running buzzer
void set_current_steps(uint16_t steps) {
	if (steps < 0) {
		current_steps = 0;
	} else if (steps >= step_goal) {
		current_steps = steps;
		buzzer_execute();
	} else {
		current_steps = steps;
	}
}


//Getter Functions
uint16_t get_step_goal(void) {
	return step_goal;
}

uint16_t get_current_steps(void) {
	return current_steps;
}

uint16_t get_current_percentage(void) {
	return (current_steps * 100)/step_goal;
}

// converts yards into meters
uint16_t get_current_m(void) {
	return (current_steps * 1143 + 625) / 1250;
}
