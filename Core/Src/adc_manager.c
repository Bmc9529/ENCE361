/*
 * adc_manager.c
 *
 *  Created on: Apr 12, 2025
 *      Author: bmc200
 */

#include "adc_manager.h"
#include "gpio.h"
#include "adc.h"


static uint16_t raw_adc[3];
static uint16_t joystick_adc[2];
static uint16_t pot_adc;


void adc_task_execute(void) {
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {

}

const uint16_t* get_joystick_positions(void) {
	joystick_adc[0] = raw_adc[1];
	joystick_adc[1] = raw_adc[2];
	return joystick_adc;
}

const uint16_t get_potentiometer_positions(void) {
	pot_adc = raw_adc[0];
	return pot_adc;
}

