/*
 * Vibration.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "buzzer.h"
#include "tim.h" // For htim16 and TIM_CHANNEL_1 defines, as well as PWM control

void buzzer_execute(void){
	// starts the buzzer
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
}

void buzzer_stop(void){
	// stops the buzzer
	HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1);
}

