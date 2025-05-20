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

// tick counter for the joystick press
static uint32_t set_goal_ticks = 0;
// bool to determine whether entering or exiting the set goal state
static bool start_goal_timer = false;
static uint16_t test_ticks = 40; //set to 40 so user can immediatly be quick about pressing it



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

	test_ticks += 1;

	buttons_update();

	switch (buttons_checkButton(UP)) {
		case PUSHED:
			increment_step(80, false);
			break;

		case RELEASED:
			break;

		case NO_CHANGE:
			break;
	}

	switch (buttons_checkButton(DOWN)) {
		// ################### NEED TO ADD TEST MODE CASE HERE #################

		//must be able to enter at any time no matter what
		case PUSHED:
			if (test_ticks < 40){
				toggle_test_state();
				test_ticks = 40; // to avoid double pressing straight out
			} else {
				test_ticks = 0;
			}
			break;

		case RELEASED:
			// code to see whether there was a double click
			break;

		case NO_CHANGE:
			break;
	}

	switch (buttons_checkButton(JOYSTICK)) {
		case PUSHED:
			//ENTER GOAL SET STATE
			start_set_goal_check();
			start_goal_timer = true;
			set_goal_ticks = HAL_GetTick();
			break;

		case RELEASED:
			// CHECK WHETHER BUTTON HAS BEEN HELD FOR >1s THEN UPDATE GOAL
			if (start_goal_timer && HAL_GetTick() < set_goal_ticks + 1000) {
				exit_set_goal();
			}
			start_goal_timer = false;
			break;

		case NO_CHANGE:
			break;
	}
	if (start_goal_timer) {
		if (HAL_GetTick() >= set_goal_ticks + 1000 ){
			enter_set_goal();
			exit_save_set_goal();
			start_goal_timer = false;

		}
	}

	//------------------------UNUSED BUTTONS--------------------------------
//	switch (buttons_checkButton(LEFT)) {
//			case PUSHED:
//				break;
//
//			case RELEASED:
//				break;
//
//			case NO_CHANGE:
//				break;
//		}
//
//
	switch (buttons_checkButton(RIGHT)) {
			case PUSHED:
				usart_toggle = !usart_toggle;
				break;

			case RELEASED:
				break;

			case NO_CHANGE:
				break;
		}
}




