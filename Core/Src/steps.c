/*
 * steps.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "steps.h"
#include "vibrator.h"
#define MAX_GOAL 50000

static uint16_t step_goal;
static uint16_t current_steps;
static uint16_t current_distance;


void step_init(void){
	step_goal = 1000;
	current_steps = 0;
	current_distance = 0;
}

// Setter Functions
void set_step_goal(uint16_t steps) {
	if (steps < 0) {
		step_goal = 0;
	} else if (steps > MAX_GOAL) {
		step_goal = MAX_GOAL;
	} else {
		step_goal = steps;
	}
}

void set_current_steps(uint16_t steps) {
	if (steps < 0) {
		current_steps = 0;
	} else if (steps >= step_goal) {
		vibrator_task_execute();
	} else {
		current_steps = steps;
	}
}

void set_current_distance(uint16_t distance) {
	if (distance < 0) {
		current_distance = 0;
	} else {
		current_distance = distance;
	}
}

//Getter Functions
uint16_t get_step_goal(void) {
	return step_goal;
}

uint16_t get_current_steps(void) {
	return current_steps;
}

uint16_t get_current_distance(void) {
	return current_distance;
}
