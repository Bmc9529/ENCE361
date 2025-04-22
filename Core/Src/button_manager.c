/*
 * button_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "buttons.h"
#include "usart.h"
#include "tim.h"
#include "pwm.h"
#include "steps.h"
#include "buzzer.h"
#include "states.h"

void button_task_init(void){
	buttons_init();
}

static uint8_t buzzer_timer = 0;

static uint32_t get_start_ticks = 0;


static uint8_t usart_toggle = 0;
uint8_t get_usart_toggle(void){
	return usart_toggle;
}


void button_task_execute(void) {
//	####################################### THIS IS FOR TESTING UNCOMMENT OR DELTE IF NOT NEEDED #####
	char x_buffer[30] = {0};
// ###################################################################################################

	if (buzzer_timer > 32) {
		buzzer_stop();
	}
	buzzer_timer += 1;

	buttons_update();

	switch (buttons_checkButton(UP)) {
		case PUSHED:
			buzzer_timer = 0;
			set_current_steps(get_current_steps() + 80);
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
			usart_toggle = !usart_toggle;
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
			get_start_ticks = HAL_GetTick();
			snprintf(x_buffer, sizeof(x_buffer), "PUSHEWD\r\n");
			HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
//			enter_set_goal();
			break;

		case RELEASED:
			// CHECK WHETHER BUTTON HAS BEEN HELD FOR >1s THEN UPDATE GOAL
			if (HAL_GetTick() >= get_start_ticks + 1000 ){
				//update the goal to the potentiometer value
				snprintf(x_buffer, sizeof(x_buffer), "Release long\r\n");
				HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
//				exit_save_set_goal();

			} else {
				snprintf(x_buffer, sizeof(x_buffer), "Release short\r\n");
				HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
//				exit_set_goal();
			}
			break;

		case NO_CHANGE:
			break;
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
//	switch (buttons_checkButton(RIGHT)) {
//			case PUSHED:
//				break;
//
//			case RELEASED:
//				break;
//
//			case NO_CHANGE:
//				break;
//		}
}




