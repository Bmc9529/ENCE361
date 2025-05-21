/*
 * filter.h
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */

#ifndef STARTUP_FILTER_H_
#define STARTUP_FILTER_H_

#include <stdint.h>

// enum to store the axes of the accelerometer and the number of axes
typedef enum{
	X_ACC,
	Y_ACC,
	Z_ACC,
	NUM_ACC
} acc_buffer_t;

#define FILTER_SIZE 30  // Number of past values to average
#if FILTER_SIZE < 2
#error "FILTER_SIZE must be at least 2"
#endif

typedef struct {
	int16_t buffer[FILTER_SIZE]; // Store past values
    uint8_t index;             // Current position in buffer
    int32_t sum;
} AveragingFilter;


void init_filter(void); //initializes the filter
int16_t AR_update_filter(acc_buffer_t filter_address, int16_t value); //Auto-regressive filter
void MA_update_filter(acc_buffer_t filter_address, int16_t value); //Moving average filter
int16_t get_average(acc_buffer_t filter_address); // getter function to return the average
uint32_t get_mag(void); // getter function to return the magnitude of the accelerometer data

#endif /* STARTUP_FILTER_H_ */
