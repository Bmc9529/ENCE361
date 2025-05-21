/*
 * steps.c
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#include "steps.h"
#include "filter.h"
#include <stdbool.h>
#include "rgb.h"
#include "pwm.h"

//#include "usart.h"
//#include <stdio.h>
//#include "button_manager.h"

#define STEP_PEAK_THRESHOLD 4750
// willing to do 4800 - 4900
#define STEP_TROUGH_THRESHOLD 3600
//willing to do 3600 - 3300
//#define SITTING_HIP_AVG 4150 // Likely not used but just in case someone was curious

// Min period between steps, pacer running at 200Hz so 250ms, elite runners are 330ms
#define COOLDOWN 30
#define MAX_PERIOD 110

// default values
static int16_t step_goal = 1000;
static int16_t current_steps = 0;

static uint32_t previous_mag = 0;
static uint32_t num_ticks = 0;
static bool count_ticks = false;

// Setter Functions
void set_step_goal(int16_t steps) {
	// sets the step goal to the value from the potentiometer	
	if (steps < MIN_GOAL) {
		step_goal = MIN_GOAL;
	} else if (steps > MAX_GOAL) {
		step_goal = MAX_GOAL;
	} else {
		step_goal = steps;
	}
}
void set_current_steps(int16_t steps) {
	// Handling for setting current steps
	if (steps < 0) {
		current_steps = 0;
	} else {
		current_steps = steps;
	}
}

void step_led_control(void) {
	// checks if its less than zero as this is an area where negative values would cause undefined issues.
	uint16_t percentage = (get_current_percentage() < 0) ? 0 : get_current_percentage();
	if (percentage < 25) {
		pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, percentage * 4);
	} else {
		pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, 100);
	}

	if (percentage >= 50) {
		rgb_led_on(RGB_LEFT);
	} else {
		rgb_led_off(RGB_LEFT);
	}

	if (percentage >= 75) {
		rgb_led_on(RGB_RIGHT);
	} else {
		rgb_led_off(RGB_RIGHT);
	}

	if (percentage >= 100) {
		rgb_led_on(RGB_DOWN);
	} else {
		rgb_led_off(RGB_DOWN);
	}

}

void check_for_step(void) {
	// checks if the step has been taken
	uint32_t current_mag = get_mag();

	// checks if the magnitude is above the threshold
	if (current_mag >= STEP_PEAK_THRESHOLD) {
		count_ticks = true;
	}
	
	// eliminates false positives by ignoring steps longer than 1s
	if (count_ticks) {
		num_ticks++;
		if (num_ticks > MAX_PERIOD) {
			count_ticks = false;
			num_ticks = 0;
		}
	}

	// checks if that there is a peak and a trough after 0.2s to eliminate false positives
	if (current_mag <= STEP_TROUGH_THRESHOLD && previous_mag > STEP_TROUGH_THRESHOLD) {
		if (num_ticks > COOLDOWN) {
			current_steps++;
		}
		num_ticks = 0;
		count_ticks = false;
	}

	previous_mag = current_mag;
//	if (get_usart_toggle()) {
//		char x_buffer[16] = {0};
//		snprintf(x_buffer, sizeof(x_buffer), "M: %lu\r\n", current_mag);
//		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
//	}
}


//Getter Functions
int16_t get_step_goal(void) {
	// getter function for the step goal
	return step_goal;
}

int16_t get_current_steps(void) {
	// getter function for the current steps
	return current_steps;
}

int16_t get_current_percentage(void) {
	// getter function for the current percentage
	if (step_goal == 0) return 0;  // prevent division by zero
	return (current_steps * 100) / step_goal;;
}

// converts yards into meters
int16_t get_current_m(void) {
	// getter function for the current distance travelled
	return (current_steps * 1143 + 625) / 1250;
}
