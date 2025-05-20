/*
 * acceleration_manager.c
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */
#include "acceleration_manager.h" // includes the acceleration manager header file
#include "imu_lsm6ds.h" // includes the IMU header file

// constants to remove the bias for each axis of the accelerometer
#define X_BIAS 200
#define Y_BIAS -142
#define Z_BIAS -135

// variables to hold the accelerometer data for each axis
static int16_t x_acc = 0;
static int16_t z_acc = 0;
static int16_t y_acc = 0;

// initializes the accelerometer 
void accelerometer_init(void) {
	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
}

// Reads the accelerometer data from the IMU
void read_accelerometer(void) {
	// as the accelerometer is 16 bits, we need to read two bytes for each axis
	uint8_t acc_x_low = imu_lsm6ds_read_byte(OUTX_L_XL);
	uint8_t acc_x_high = imu_lsm6ds_read_byte(OUTX_H_XL);
	// bit shifts the high byte to the left by 8 bits and combines it with the low byte then casts it to a uint16_t
	x_acc = (uint16_t)(acc_x_high << 8) | acc_x_low;
	
	// reads the y axis data
	uint8_t acc_y_low = imu_lsm6ds_read_byte(OUTY_L_XL);
	uint8_t acc_y_high = imu_lsm6ds_read_byte(OUTY_H_XL);
	// bit shifts the high byte to the left by 8 bits and combines it with the low byte then casts it to a uint16_t
	y_acc = (uint16_t)(acc_y_high << 8) | acc_y_low;

	// reads the z axis data
	uint8_t acc_z_low = imu_lsm6ds_read_byte(OUTZ_L_XL);
	uint8_t acc_z_high = imu_lsm6ds_read_byte(OUTZ_H_XL);
	// bit shifts the high byte to the left by 8 bits and combines it with the low byte then casts it to a uint16_t
	z_acc = (uint16_t)(acc_z_high << 8) | acc_z_low;
}

// Returns the raw x data from the accelerometer
int16_t get_x_acc(void) {
	// adds constant to counteract x bias
	return x_acc + X_BIAS;
	
}

// getter function for the raw y data from the accelerometer
int16_t get_y_acc(void) {
	// adds constant to counteract y bias
	return y_acc + Y_BIAS;
}

// getter function for the raw x data from the accelerometer
int16_t get_z_acc(void) {
	// adds constant to counteract z bias
	return z_acc + Z_BIAS;
}

// getter function for the raw magnitude of the accelerometer
uint32_t get_raw_mag(void) {
	// squares the x, y, and z data, casts them to a uint32_t and adds them together
	return (uint32_t)get_x_acc()*get_x_acc() + (uint32_t)get_y_acc()*get_y_acc() + (uint32_t)get_z_acc()*get_z_acc();
}
