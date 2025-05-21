/*
 * ld1_blinker.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "ld1_blinker.h"
#include "gpio.h" // These give pin toggling and includes main include for pin names

// toggle LED1
void blinky_task_execute(void){
	HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
}
