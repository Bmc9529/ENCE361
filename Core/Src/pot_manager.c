/*
 * pot_manager.c
 *
 *  Created on: Apr 22, 2025
 *      Author: bmc200
 */

#include "pot_manager.h"
#include "adc_manager.h" // To get the raw adc values

// threshold values for the potentiometer
#define MIN_POT 180
#define MAX_POT 4095


uint8_t get_pot_percentage(void) {
	// returns the potentiometer position as a percentage
	uint8_t percentage = 0;

	if (get_potentiometer_position() > MIN_POT) {
		if (get_potentiometer_position() < MAX_POT) {
			// converts the potentiometer position to a percentage
			percentage = ((get_potentiometer_position() - MIN_POT) * 100) / (MAX_POT - MIN_POT);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}
