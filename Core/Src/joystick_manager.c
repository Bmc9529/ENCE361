/*
 * joystick_manager.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */


#include "joystick_manager.h"
#include "adc_manager.h" // To get the raw adc values

// Note up and right decreases y and x adc values
// band values for each direction minium and maximum of the joystick value
#define RIGHT_BAND 2255
#define RIGHT_MIN 480
#define LEFT_BAND 2400
#define LEFT_MAX 4040
#define DOWN_BAND 2315
#define DOWN_MAX 4050
#define UP_BAND 2235
#define UP_MIN 300


uint8_t left_percentage(void) {
	// to calculate the left percentage of the joystick
	uint8_t percentage = 0;
	if (get_joystick_x_pos() > LEFT_BAND) {
		//ensures the value can reach 100%
		if (get_joystick_x_pos() < LEFT_MAX) { 
			percentage = ((get_joystick_x_pos() - LEFT_BAND) * 100) / (LEFT_MAX - LEFT_BAND);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t right_percentage(void) {
	// to calculate the left percentage of the joystick
	uint8_t percentage = 0;
		//ensures the value can reach 100%
	if (get_joystick_x_pos() < RIGHT_BAND) {
		if (get_joystick_x_pos() > RIGHT_MIN) {
			percentage = ((RIGHT_BAND - get_joystick_x_pos()) * 100) / (RIGHT_BAND - RIGHT_MIN);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t up_percentage(void) {
	// to calculate the left percentage of the joystick
	uint8_t percentage = 0;
	//ensures the value can reach 100%
	if (get_joystick_y_pos() < UP_BAND) {
		if (get_joystick_y_pos() > UP_MIN) {
			percentage = ((UP_BAND - get_joystick_y_pos()) * 100) / (UP_BAND - UP_MIN);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

uint8_t down_percentage(void) {
	// to calculate the left percentage of the joystick
	uint8_t percentage = 0;
	//ensures the value can reach 100%
	if (get_joystick_y_pos() > DOWN_BAND) {
		if (get_joystick_y_pos() < DOWN_MAX) {
			percentage = ((get_joystick_y_pos() - DOWN_BAND) * 100) / (DOWN_MAX - DOWN_BAND);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}

