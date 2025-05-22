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


void init_filter(void); //initializes the filter
void MA_update_filter(acc_buffer_t filter_address, int16_t value); //Moving average filter
int16_t get_average(acc_buffer_t filter_address); // getter function to return the average
uint32_t get_mag(void); // getter function to return the magnitude of the accelerometer data

#endif /* STARTUP_FILTER_H_ */
