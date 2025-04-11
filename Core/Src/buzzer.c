/*
 * Vibration.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "buzzer.h"
#include "gpio.h"
#include "main.h"
#include "tim.h"

void buzzer_stop(void) {
	HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == TIM2) {
		buzzer_stop();
	}
}

void buzzer_task_execute(void){
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
	__HAL_TIM_SET_COUNTER(&htim2, 0);
	HAL_TIM_Base_Start_IT(&htim2);
}
