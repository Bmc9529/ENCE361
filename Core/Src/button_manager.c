/*
 * button_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "buttons.h"
#include "rgb.h"
#include "usart.h"
#include "tim.h"
#include "pwm.h"
#include "steps.h"
#include "buzzer.h"
#include "states.h"

void button_task_init(void){
	rgb_colour_all_on();
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_3);
	buttons_init();
}

static uint8_t buzzer_timer = 0;

static uint8_t usart_toggle = 0;

uint8_t get_usart_toggle(void){
	return usart_toggle;
}


void button_task_execute(void) {
	if (buzzer_timer > 32) {
		buzzer_stop();
	}
	buzzer_timer += 1;

	buttons_update();
	if (buttons_checkButton(UP) == PUSHED){
		buzzer_timer = 0;
		set_current_steps(get_current_steps() + 80);
	}

	if (buttons_checkButton(DOWN) == PUSHED){
//		usart_toggle = !usart_toggle;
		display_current_state();
	}

	if (buttons_checkButton(RIGHT) == PUSHED){
		change_state_forward();
	}

	if ((buttons_checkButton(LEFT) == PUSHED)){
		change_state_backward();
	}

	if (buttons_checkButton(JOYSTICK) == PUSHED){
			change_unit();
		}
}


