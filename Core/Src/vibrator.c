/*
 * Vibration.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "vibrator.h"
#include "gpio.h"
#include "main.h"
#include "tim.h"

void vibrator_task_execute(void){
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
//	HAL_GPIO_WritePin(VIBRATOR_GPIO_Port, VIBRATOR_Pin, GPIO_PIN_SET);
}
