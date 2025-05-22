/*
 * filter.c
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */
#include "filter.h"
#include "acceleration_manager.h" //for getting the accelerometer data
#include <string.h> // For memset()

#define FILTER_SIZE 30  // Number of past values to average
#if FILTER_SIZE < 2
#error "FILTER_SIZE must be at least 2"
#endif

typedef struct {
	int16_t buffer[FILTER_SIZE]; // Store past values
    uint8_t index;             // Current position in buffer
    int32_t sum;
} AveragingFilter;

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

// Runs at 200Hz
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
	// returns average of specified filter
	return (int16_t)((filters[filter_address].sum + FILTER_SIZE/2) / FILTER_SIZE);
}

uint32_t get_mag(void) {
	// returns the magitude of the accelerometer data and bitshifts it 16 bits to the right to prevent overflow
	return ((uint32_t)get_average(X_ACC)*get_average(X_ACC) + (uint32_t)get_average(Y_ACC)*get_average(Y_ACC) + (uint32_t)get_average(Z_ACC)*get_average(Z_ACC)) >> 16;
}
