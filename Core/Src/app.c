/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "tim.h"
#include "tasks.h"
#include "app.h"




void app_main(void){
	tasks_init();
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_3);
	while (1){
		pacer_execute();
	}
}

