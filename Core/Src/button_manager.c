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
// ######## TESTING INCLUDES ##############
#include "usart.h" // For sending UART packages for testing data.
// ########################################

// initializes the buttons
void button_task_init(void){
	buttons_init();
}

static uint32_t set_goal_ticks = 0; // tick counter for the joystick press
static bool start_goal_timer = false; // bool to determine whether entering or exiting the set goal state
static uint16_t test_ticks = 40; //set to 40 so user can immediatly be quick about pressing it


// #################### TESTING VARIABLES #####################
static uint8_t usart_toggle = 0;
uint8_t get_usart_toggle(void){
	return usart_toggle;
}


void button_task_execute(void) {
//	####################################### THIS IS FOR TESTING UNCOMMENT OR DELTE IF NOT NEEDED #####
//	char x_buffer[30] = {0};
//	snprintf(x_buffer, sizeof(x_buffer), "Something\r\n");
//	HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
// ###################################################################################################


	test_ticks += 1; //tick counter for double press
	// checks if any of the buttons have been pressed
	buttons_update();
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
			enter_wset_goal(); 
			exit_save_set_goal();
			start_goal_timer = false; //exited set goal state

		}
	}

	switch (buttons_checkButton(RIGHT)) {
		// USART toggle
			case PUSHED:
				// usart toggle
				usart_toggle = !usart_toggle;
				break;

			case RELEASED:
				break;

			case NO_CHANGE:
				break;
		}
}




