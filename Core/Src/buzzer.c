/*
 * Vibration.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "buzzer.h"
#include "tim.h" // For htim16 and TIM_CHANNEL_1 defines, as well as PWM control
#include "states.h"


void buzzer_execute(void){
	if (get_current_state() < NUM_STATES) {
		HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
	}
}

void buzzer_stop(void){
	HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1);
}

