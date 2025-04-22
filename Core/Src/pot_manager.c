/*
 * pot_manager.c
 *
 *  Created on: Apr 22, 2025
 *      Author: bmc200
 */

#include "pot_manager.h"
#include "adc_manager.h" // To get the raw adc values

// Note up and right decreases y and x adc values
#define MIN_POT 180
#define MAX_POT 4095


uint8_t get_pot_percentage(void) {
	uint8_t percentage = 0;

	if (get_potentiometer_position() > MIN_POT) {
		if (get_potentiometer_position() < MAX_POT) {
			percentage = ((get_potentiometer_position() - MIN_POT) * 100) / (MAX_POT - MIN_POT);
		} else {
			percentage = 100;
		}
	}
	return percentage;
}
