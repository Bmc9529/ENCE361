/*
 * joystick_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include <stdint.h>
#include "joystick_manager.h"
#include "adc_manager.h"
#include "states.h"

#define RIGHT_BAND 2255
#define RIGHT_MIN 480
#define LEFT_BAND 2400
#define LEFT_MAX 4040
#define DOWN_BAND 2315
#define DOWN_MAX 4050
#define UP_BAND 2235
#define UP_MIN 300


uint8_t left_percentage(void) {
	uint8_t percentage = 0;

	if (get_joystick_positions()[1] > LEFT_BAND) {
		if (get_joystick_positions()[1] < LEFT_MAX) {
			percentage = ((get_joystick_positions()[1] - LEFT_BAND) * 100) / (LEFT_MAX - LEFT_BAND);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t right_percentage(void) {
	uint8_t percentage = 0;

	if (get_joystick_positions()[1] < RIGHT_BAND) {
		if (get_joystick_positions()[1] > RIGHT_MIN) {
			percentage = ((RIGHT_BAND - get_joystick_positions()[1]) * 100) / (RIGHT_BAND - RIGHT_MIN);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t up_percentage(void) {
	uint8_t percentage = 0;

	if (get_joystick_positions()[0] < UP_BAND) {
		if (get_joystick_positions()[0] > UP_MIN) {
			percentage = ((UP_BAND - get_joystick_positions()[0]) * 100) / (UP_BAND - UP_MIN);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t down_percentage(void) {
	uint8_t percentage = 0;

	if (get_joystick_positions()[0] > DOWN_BAND) {
		if (get_joystick_positions()[0] < DOWN_MAX) {
			percentage = ((get_joystick_positions()[0] - DOWN_BAND) * 100) / (DOWN_MAX - DOWN_BAND);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}




