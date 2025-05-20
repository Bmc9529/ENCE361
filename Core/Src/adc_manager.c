/*
 * adc_manager.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#include "adc_manager.h" // includes the ADC manager header file
#include "gpio.h" //for main include
#include "adc.h" //  for using the ADC

// efficiently store the ADC values required using an enum
enum adc_values {
	POT_POS,
	Y_POS,
	X_POS
};

// buffer for the ADC values to be stored in
static uint16_t raw_adc[3];

// runs the ADC to get the values
void adc_task_execute(void) {
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
}

// needs this for the interrupt service routine to work
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
}

// getter function for the joystick x position
const uint16_t get_joystick_x_pos(void) {
	return raw_adc[X_POS];
}
// getter function for the joystick y position
const uint16_t get_joystick_y_pos(void) {
	return raw_adc[Y_POS];
}

// getter function for the potentiometer position
const uint16_t get_potentiometer_position(void) {
	return raw_adc[POT_POS];
}
