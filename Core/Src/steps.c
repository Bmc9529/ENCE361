/*
 * steps.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "steps.h"
#include "filter.h"

#include "usart.h"
#include <stdio.h>
#include "button_manager.h"

#define STEP_VAR_THRESHOLD 5000
#define STEP_THRESHOLD 5000
#define COOLDOWN 40

#define OUTPUT_BUFFER 10
typedef struct {
	uint32_t buffer[OUTPUT_BUFFER]; // Store past values
    uint8_t index;
    uint32_t sum;
    // Current position in buffer
} Outputs;



// default values
static int16_t step_goal = 1000;
static int16_t current_steps = 0;

static Outputs ouputs = {0};
static Outputs variance = {0};
static uint32_t mean_mag = 0;
static uint32_t step_var = 0;
static uint32_t previous_mag = 0;
static uint32_t sample_num = 0;

// Setter Functions
void set_step_goal(int16_t steps) {
	if (steps < MIN_GOAL) {
		step_goal = MIN_GOAL;
	} else if (steps > MAX_GOAL) {
		step_goal = MAX_GOAL;
	} else {
		step_goal = steps;
	}
}
// Handling for setting current steps and running buzzer
void set_current_steps(int16_t steps) {
	if (steps < 0) {
		current_steps = 0;
	} else {
		current_steps = steps;
	}
}


void check_for_step(void) {
	uint32_t current_mag = get_mag();

	if (current_mag >= STEP_THRESHOLD && previous_mag < STEP_THRESHOLD && (variance.sum/OUTPUT_BUFFER) > STEP_VAR_THRESHOLD) {
		if (sample_num > COOLDOWN) {
			current_steps++;
		}
		sample_num = 0;
	}
	sample_num++;

	ouputs.sum -= ouputs.buffer[ouputs.index];
	ouputs.buffer[ouputs.index] = current_mag;
	ouputs.sum += current_mag;
	ouputs.index = (ouputs.index + 1) % OUTPUT_BUFFER;
	mean_mag = ouputs.sum/OUTPUT_BUFFER;

	step_var = 0;
	for (uint8_t i=0; i<OUTPUT_BUFFER; i++) {
		step_var += ((int32_t)(ouputs.buffer[i] - mean_mag)) * ((int32_t)(ouputs.buffer[i] - mean_mag)) >> 8;
	}

	variance.sum -= variance.buffer[variance.index];
	variance.buffer[variance.index] = step_var;
	variance.sum += step_var;
	variance.index = (variance.index + 1) % OUTPUT_BUFFER;

	previous_mag = current_mag;
	if (get_usart_toggle()) {
		char x_buffer[16] = {0};
		snprintf(x_buffer, sizeof(x_buffer), "M: %lu\r\n", variance.sum/OUTPUT_BUFFER);
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	}
}


//Getter Functions
int16_t get_step_goal(void) {
	return step_goal;
}

int16_t get_current_steps(void) {
	return current_steps;
}

int16_t get_current_percentage(void) {
	return (current_steps * 100)/step_goal;
}

// converts yards into meters
int16_t get_current_m(void) {
	return (current_steps * 1143 + 625) / 1250;
}
