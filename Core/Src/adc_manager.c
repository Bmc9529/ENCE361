/*
 * adc_manager.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200 231243
 */

#include "adc_manager.h"
#include "gpio.h"
#include "adc.h"

enum adc_values {
	POT_POS,
	Y_POS,
	X_POS
};

static uint16_t raw_adc[3];

void adc_task_execute(void) {
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {

}

const uint16_t get_joystick_x_pos(void) {
	return raw_adc[X_POS];
}

const uint16_t get_joystick_y_pos(void) {
	return raw_adc[Y_POS];
}

const uint16_t get_potentiometer_position(void) {
	return raw_adc[POT_POS];
}
