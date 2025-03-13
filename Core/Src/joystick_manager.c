/*
 * joystick_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "adc.h"

static uint16_t raw_adc[2];

void joystick_task_execute(void) {
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {

}

const uint16_t* get_joystick_positions(void) {
	return raw_adc;
}
