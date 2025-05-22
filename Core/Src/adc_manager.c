/*
 * adc_manager.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#include "adc_manager.h" // includes the ADC manager header file
#include "gpio.h" //for main include
#include "adc.h" //  for using the ADC

// Enum used to index the raw_adc array with human readable names
enum adc_values {
	POT_POS,
	Y_POS,
	X_POS
};

static uint16_t raw_adc[3]; // buffer for the ADC values to be stored in, filled using DMA

// Runs at 25Hz
void adc_task_execute(void) {
	// Tells the DMA to send data from the ADC to the raw_adc array
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
}

// Function for the ADC to call, needs to be defined but doesnt need to be used.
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
