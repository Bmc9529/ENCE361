/*
 * Vibration.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "buzzer.h"
#include "gpio.h"
#include "tim.h"

void buzzer_execute(void){
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
}

void buzzer_stop(void){
	HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1);
}

