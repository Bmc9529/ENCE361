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
    char* name;                          // Name of the state (e.g., "Current Steps")
    uint16_t (*get_value)(void);          // Function to get the value to display for this state
    char* unit;                          // Units to display for this state (e.g., "steps", "meters")
} print_info_t;

static state_t current_state = STATE_CURRENT_STEPS;  // Start from current steps state

static print_info_t state_info[NUM_STATES] = {
    {"Steps", get_current_steps, "steps"},
    {"Goal", get_current_steps, "%"},
    {"Distance", get_current_distance, "km"}
};

void change_state_forward(void) {
    current_state = (current_state + 1) % NUM_STATES;
}

void change_state_backward(void) {
    current_state = (current_state - 1 + NUM_STATES) % NUM_STATES;
}

void change_unit(void) {
    // Change the units for the current state
    if (current_state == STATE_DISTANCE_TRAVELLED) {
        // Toggle between kilometers and miles
        if (strcmp(state_info[current_state].unit, "km") == 0) {
        	state_info[current_state].unit = "yd";
        } else {
        	state_info[current_state].unit = "km";
        }
    }
    // Add logic for other states if necessary
}


static char x_buffer[40] = {0};
void display_current_state(void) {
	memset(x_buffer, 0, sizeof(x_buffer));
	snprintf(x_buffer, sizeof(x_buffer), "%s\r\n", state_names[current_state]);
	HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	memset(x_buffer, 0, sizeof(x_buffer));
	snprintf(x_buffer, sizeof(x_buffer), "%s: %d %s\r\n", state_info[current_state].name, state_info[current_state].get_value(), state_info[current_state].unit);
	HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
}




