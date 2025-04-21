/*
 * states.c
 *
 *  Created on: Apr 11, 2025
 *      Author: bmc200
 */

#include "states.h"
#include <stdint.h>
#include <stdio.h>
#include "steps.h"
#include "usart.h"
#include "joystick_manager.h"
#include "adc_manager.h"


typedef enum {
    STATE_CURRENT_STEPS,
    STATE_GOAL_PROGRESS,
    STATE_DISTANCE_TRAVELLED,
    NUM_STATES,
	SET_GOAL,
	TEST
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


void enter_set_goal(void) {
	if (current_state == STATE_GOAL_PROGRESS) {
		current_state = SET_GOAL;
	}
}
void exit_save_set_goal(void) {
	if (current_state == SET_GOAL) {
		current_state = STATE_GOAL_PROGRESS;
		uint16_t new_goal = get_potentiometer_position();
		set_step_goal(new_goal);
	}
}
void exit_set_goal(void) {
	if (current_state == SET_GOAL) {
		current_state = STATE_GOAL_PROGRESS;
	}
}

void enter_test(void) {
    current_state = TEST;
}
void exit_test(void) {
	current_state = STATE_CURRENT_STEPS;
}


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

void state_task_execute(void) {
	if (current_state < NUM_STATES) {
		if (left_percentage() > 49) {
			change_state_backward();
		}

		if (right_percentage() > 49) {
			change_state_forward();
		}

		if (up_percentage() > 49) {
			change_unit();
		}
	} else {
		if (buttons_checkButton(JOYSTICK) == PUSHED){
			}

			if (buttons_checkButton(JOYSTICK) == RELEASED){
			}

	}
}


static char x_buffer[40] = {0};

print_lines_t display_current_state(void) {
	if (current_state == STATE_DISTANCE_TRAVELLED && strcmp(state_info[current_state].unit, "km") == 0) {
		uint8_t m_rounded = (state_info[current_state].get_value() % 1000)/10;
		uint8_t km = state_info[current_state].get_value()/1000;
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "%s:\n%u.%02u %s", state_info[current_state].title,km, m_rounded, state_info[current_state].unit);
		return parse_lines(x_buffer);
		//		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);

	} else {
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "%s:\n%u %s", state_info[current_state].title, state_info[current_state].get_value(), state_info[current_state].unit);
		return parse_lines(x_buffer);
		//		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	}
}




