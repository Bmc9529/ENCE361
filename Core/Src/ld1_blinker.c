/*
 * ld1_blinker.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "main.h"

void blinky_task_execute(void){
	HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
}
