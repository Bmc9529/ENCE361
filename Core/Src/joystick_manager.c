/*
 * joystick_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include <stdint.h>
#include "joystick_manager.h"
#include "gpio.h"
#include "adc.h"
#include "states.h"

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

uint8_t left_percentage(void) {
	uint8_t percentage = 0;

	if (raw_adc[1] > LEFT_BAND) {
		if (raw_adc[1] < LEFT_MAX) {
			percentage = ((raw_adc[1] - LEFT_BAND) * 100) / (LEFT_MAX - LEFT_BAND);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t right_percentage(void) {
	uint8_t percentage = 0;

	if (raw_adc[1] < RIGHT_BAND) {
		if (raw_adc[1] > RIGHT_MIN) {
			percentage = ((RIGHT_BAND - raw_adc[1]) * 100) / (RIGHT_BAND - RIGHT_MIN);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t up_percentage(void) {
	uint8_t percentage = 0;

	if (raw_adc[0] < UP_BAND) {
		if (raw_adc[0] > UP_MIN) {
			percentage = ((UP_BAND - raw_adc[0]) * 100) / (UP_BAND - UP_MIN);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t down_percentage(void) {
	uint8_t percentage = 0;

	if (raw_adc[0] > DOWN_BAND) {
		if (raw_adc[0] < DOWN_MAX) {
			percentage = ((raw_adc[0] - DOWN_BAND) * 100) / (DOWN_MAX - DOWN_BAND);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}




