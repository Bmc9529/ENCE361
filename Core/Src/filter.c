/*
 * filter.c
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */
#include "filter.h"
#include "acceleration_manager.h" //for getting the accelerometer data
#include <string.h> // For memset()

// creates an array of averaging filter structs for each axis
static AveragingFilter filters[NUM_ACC];

void init_filter(void) {
	// makes a filter for each axis
	for (uint8_t i = 0; i < NUM_ACC; i++) {
		memset(filters[i].buffer, 0, sizeof(filters[i].buffer)); // Zero out the buffer
		filters[i].index = 0;
		filters[i].sum = 0;
	}
}


int16_t AR_update_filter(acc_buffer_t filter_address, int16_t value) {
	// Auto-regressive filter 
	uint8_t prev_index = filters[filter_address].index; 
	filters[filter_address].index++; 
	// overflow check
	if (filters[filter_address].index >= FILTER_SIZE) {
		filters[filter_address].index = 0;
	}
	// use a=0.9 for the filter equation
	filters[filter_address].buffer[filters[filter_address].index] = 90*filters[filter_address].buffer[prev_index]/100 + 10*value/100;
	return filters[filter_address].buffer[filters[filter_address].index]; 
}

void MA_update_filter(acc_buffer_t filter_address, int16_t value) {
	// Moving average filter 
	// Subtract the oldest sample from the sum
	filters[filter_address].sum -= filters[filter_address].buffer[filters[filter_address].index];

	// Store the new sample and add it to the sum
	filters[filter_address].buffer[filters[filter_address].index] = value;
	filters[filter_address].sum += value;

	// Update index (circular buffer)
	filters[filter_address].index = (filters[filter_address].index + 1) % FILTER_SIZE;
}

int16_t get_average(acc_buffer_t filter_address) {
	// returns average 
	return (int16_t)((filters[filter_address].sum + FILTER_SIZE/2) / FILTER_SIZE);
}

uint32_t get_mag(void) {
	// returns the magitude of the accelerometer data and bitshifts it 16 bits to the right
	return ((uint32_t)get_average(X_ACC)*get_average(X_ACC) + (uint32_t)get_average(Y_ACC)*get_average(Y_ACC) + (uint32_t)get_average(Z_ACC)*get_average(Z_ACC)) >> 16;
}
