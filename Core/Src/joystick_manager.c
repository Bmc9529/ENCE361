/*
 * joystick_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "adc.h"

#define RIGHT_BAND 2255
#define RIGHT_MIN 480
#define LEFT_BAND 2400
#define LEFT_MAX 4040
#define DOWN_BAND 2315
#define DOWN_MAX 4050
#define UP_BAND 2235
#define UP_MIN 300

static uint16_t raw_adc[2];

void joystick_task_execute(void) {
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {

}

const uint16_t* get_joystick_positions(void) {
	return raw_adc;
}
