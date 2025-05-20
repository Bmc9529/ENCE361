/*
 * acceleration_manager.h
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */

#ifndef INC_ACCELERATION_MANAGER_H_
#define INC_ACCELERATION_MANAGER_H_

#include <stdint.h>

// sets up the accelerometer
void accelerometer_init(void);

// Reads the accelerometer data from the IMU
void read_accelerometer(void);

// These function will return the raw x,y,z accelerometer data normalized with the bias
int16_t get_x_acc(void);
int16_t get_y_acc(void);
int16_t get_z_acc(void);

// this fuction returns the raw magnitude of the accelerometer
uint32_t get_raw_mag(void);

#endif /* INC_ACCELERATION_MANAGER_H_ */
