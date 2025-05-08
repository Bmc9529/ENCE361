/*
 * filter.c
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */
#include "filter.h"
#include "acceleration_manager.h"
#include <string.h> // For memset()


static AveragingFilter filters[NUM_ACC];

void init_filter(void) {
	for (uint8_t i = 0; i < NUM_ACC; i++) {
		memset(filters[i].buffer, 0, sizeof(filters[i].buffer)); // Zero out the buffer
		filters[i].index = 0;
	}
}

int16_t filter_buffer(acc_buffer_t filter_address, int16_t value) {
	filters[filter_address].buffer[filters[filter_address].index] = value;
	filters[filter_address].index++;
	if (filters[filter_address].index >= FILTER_SIZE) {
		filters[filter_address].index = 0;
	}
	int32_t sum = 0;
	for (uint8_t i = 0; i < FILTER_SIZE; i++) {
		sum += filters[filter_address].buffer[i];
	}
	return (int16_t)(sum/FILTER_SIZE);
}
