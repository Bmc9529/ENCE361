/*
 * adc_manager.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#include "adc_manager.h" // includes the ADC manager header file
#include "gpio.h" //for main include
#include "adc.h" //  for using the ADC

// store the ADC values required using an enum
enum adc_values {
	POT_POS,
	Y_POS,
	X_POS
};

static uint16_t raw_adc[3]; // buffer for the ADC values to be stored in


void adc_task_execute(void) {
	// runs the ADC to get the values
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
}

// needs this for the interrupt service routine to work
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
}

const uint16_t get_joystick_x_pos(void) {
	// getter function for the joystick x position
	return raw_adc[X_POS];
}
const uint16_t get_joystick_y_pos(void) {
	// getter function for the joystick y position
	return raw_adc[Y_POS];
}

const uint16_t get_potentiometer_position(void) {
	// getter function for the potentiometer position
	return raw_adc[POT_POS];
}
