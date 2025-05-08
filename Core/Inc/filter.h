/*
 * filter.h
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */

#ifndef STARTUP_FILTER_H_
#define STARTUP_FILTER_H_

#include <stdint.h>

typedef enum{
	X_ACC,
	Y_ACC,
	Z_ACC,
	NUM_ACC
} acc_buffer_t;

#define FILTER_SIZE 10  // Number of past values to average

typedef struct {
	int16_t buffer[FILTER_SIZE]; // Store past values
    uint8_t index;             // Current position in buffer
} AveragingFilter;


void init_filter(void);
int16_t filter_buffer(acc_buffer_t filter_address, int16_t value);

#endif /* STARTUP_FILTER_H_ */
