/*
 * button_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "button_manager.h"
#include "buttons.h" // For buttons update and dealing with buttons
#include "gpio.h" // Uses HAL_GetTick() for timing pressing
#include "steps.h" // For incrementing the steps (set_current_steps/get_current_steps)
#include "states.h" // For entering and exiting set_goal states
#include <stdbool.h>

static uint32_t set_goal_ticks = 0; // tick counter for the joystick press
static bool start_goal_timer = false; // bool to determine whether entering or exiting the set goal state
static uint16_t test_ticks = 40; //Prevents user cant immediatly enter test mode by pressing button on startup

// initializes the buttons
void button_task_init(void){
	buttons_init();
}

// Runs at 100Hz
void button_task_execute(void) {
	test_ticks += 1; //tick counter for double press to enter test mode
	
	buttons_update();
	// Buttons use switch case, as subsequent calls to buttons_checkButton() will change the state of the button
	switch (buttons_checkButton(UP)) {
		// up button increments the step goal by 80
		case PUSHED:
			increment_step(80, false);
			break;

		case RELEASED:
			break;

		case NO_CHANGE:
			break;
	}

	switch (buttons_checkButton(DOWN)) {
		// checks if the button has been pressed twice in 400ms to enter test mode
		case PUSHED:
			if (test_ticks < 40){
				toggle_test_state(); //enter test state
				test_ticks = 40; // to avoid double pressing straight out
			} else {
				test_ticks = 0;	// reset the test_ticks to 0 as its the first press
			}
			break;

		case RELEASED:
			// code to see whether there was a double click
			break;

		case NO_CHANGE:
			break;
	}

	switch (buttons_checkButton(JOYSTICK)) {
		// entering and exiting set goal state 
		case PUSHED:
			start_set_goal_check(); // checks in the goal progress state
			start_goal_timer = true; // to enter the set goal state
			set_goal_ticks = HAL_GetTick(); //get the current tick count
			break;

		case RELEASED:
			// dont save goal if joystick released before its been held for 1 second
			if (start_goal_timer && HAL_GetTick() < set_goal_ticks + 1000) {
				exit_set_goal();
			}
			start_goal_timer = false; //exited set goal state
			break;

		case NO_CHANGE:
			break;
	}
	if (start_goal_timer) {
		// check joystick held for over a second
		if (HAL_GetTick() >= set_goal_ticks + 1000 ){
			enter_set_goal(); 
			exit_save_set_goal();
			start_goal_timer = false; //exited set goal state

		}
	}
}




