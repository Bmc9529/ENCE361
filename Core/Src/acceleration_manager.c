/*
 * acceleration_manager.c
 *
 *  Created on: May 8, 2025
 *      Author: bmc200
 */
#include "acceleration_manager.h"
#include "imu_lsm6ds.h"

#define X_BIAS 200
#define Y_BIAS -142
#define Z_BIAS -135

static int16_t x_acc = 0;
static int16_t z_acc = 0;
static int16_t y_acc = 0;

void accelerometer_init(void) {
	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
}

void read_accelerometer(void) {
	uint8_t acc_x_low = imu_lsm6ds_read_byte(OUTX_L_XL);
	uint8_t acc_x_high = imu_lsm6ds_read_byte(OUTX_H_XL);
	x_acc = (uint16_t)(acc_x_high << 8) | acc_x_low;

	uint8_t acc_y_low = imu_lsm6ds_read_byte(OUTY_L_XL);
	uint8_t acc_y_high = imu_lsm6ds_read_byte(OUTY_H_XL);
	y_acc = (uint16_t)(acc_y_high << 8) | acc_y_low;

	uint8_t acc_z_low = imu_lsm6ds_read_byte(OUTZ_L_XL);
	uint8_t acc_z_high = imu_lsm6ds_read_byte(OUTZ_H_XL);
	z_acc = (uint16_t)(acc_z_high << 8) | acc_z_low;
}

int16_t get_x_acc(void) {
	return x_acc + X_BIAS;
}

int16_t get_y_acc(void) {
	return y_acc + Y_BIAS;
}

int16_t get_z_acc(void) {
	return z_acc + Z_BIAS;
}

uint32_t get_raw_mag(void) {
	return (uint32_t)get_x_acc()*get_x_acc() + (uint32_t)get_y_acc()*get_y_acc() + (uint32_t)get_z_acc()*get_z_acc();
}
