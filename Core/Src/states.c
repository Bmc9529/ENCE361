/*
 * states.c
 *
 *  Created on: Apr 11, 2025
 *      Author: bmc200
 */

#include "states.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "steps.h"
#include "usart.h"

typedef enum {
    STATE_CURRENT_STEPS,
    STATE_GOAL_PROGRESS,
    STATE_DISTANCE_TRAVELLED,
    NUM_STATES
} state_t;

const char* state_names[NUM_STATES] = {
    "STATE_CURRENT_STEPS",
    "STATE_GOAL_PROGRESS",
    "STATE_DISTANCE_TRAVELLED"
};

typedef struct {
    char* title;                          // Name of the state (e.g., "Current Steps")
    uint16_t (*get_value)(void);          // Function to get the value to display for this state
    char* unit;                          // Units to display for this state (e.g., "steps", "meters")
} print_info_t;

static state_t current_state = STATE_CURRENT_STEPS;  // Start from current steps state

static print_info_t state_info[NUM_STATES] = {
    {"Current Steps", get_current_steps, "steps"},
    {"Goal Percentage", get_current_percentage, "%"},
    {"Current Distance", get_current_m, "km"}
};

void change_state_forward(void) {
    current_state = (current_state + 1) % NUM_STATES;
}

void change_state_backward(void) {
    current_state = (current_state - 1 + NUM_STATES) % NUM_STATES;
}

void change_unit(void) {
    // Change the units for the current state
    if (current_state == STATE_CURRENT_STEPS) {
        // Toggle between number of steps and percentage of goal
        if (strcmp(state_info[current_state].unit, "steps") == 0) {
        	state_info[current_state].unit = "%";
        	state_info[current_state].get_value = get_current_percentage;
		} else {
			state_info[current_state].unit = "steps";
			state_info[current_state].get_value = get_current_steps;
		}

    } else if (current_state == STATE_DISTANCE_TRAVELLED) {
        // Toggle between kilometers and miles
        if (strcmp(state_info[current_state].unit, "km") == 0) {
        	state_info[current_state].unit = "yd";
        	state_info[current_state].get_value = get_current_steps;
        } else {
        	state_info[current_state].unit = "km";
        	state_info[current_state].get_value = get_current_m;
        }
    }
}


static char x_buffer[40] = {0};
void display_current_state(void) {
	if (current_state == STATE_DISTANCE_TRAVELLED && strcmp(state_info[current_state].unit, "km") == 0) {
		// Toggle between kilometers and miles
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "%s\r\n", state_names[current_state]);
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
		uint8_t m_rounded = (state_info[current_state].get_value() % 1000)/10;
		uint8_t km = state_info[current_state].get_value()/1000;
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "%s:\r\n%u.%02u %s\r\n", state_info[current_state].title,km, m_rounded, state_info[current_state].unit);
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	} else {
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "%s\r\n", state_names[current_state]);
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "%s:\r\n%u %s\r\n", state_info[current_state].title, state_info[current_state].get_value(), state_info[current_state].unit);
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	}
}




