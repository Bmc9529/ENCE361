/*
 * states.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#include "states.h"
#include <stdio.h>
#include <string.h> // For strcmp
#include "steps.h" //For printing the data to the screen
#include "usart.h" //For USART comminication 
#include "joystick_manager.h" //To work out which direction the joystick has been moved to change the state
#include "pot_manager.h" // to set the new goal from the potentiometer
#include "print.h" // For line length and max lines
#include "buzzer.h"
//#include "screen.h"

#define TEST_MODE_MULTIPLIER 2 //to increase the speed of the steps changing in the test state

// State names 
const char* state_names[NUM_STATES] = {
    "STATE_CURRENT_STEPS",
    "STATE_GOAL_PROGRESS",
    "STATE_DISTANCE_TRAVELLED"
};

// ---------------------- DEFAULT CONFIGS --------------------------------
static state_t current_state = STATE_CURRENT_STEPS;  // Start from current steps state

static print_info_t state_info[NUM_STATES] = {
	// holds the states, their values and default units
    {"Current Steps", get_current_steps, "steps"},
    {"Goal Progress", get_current_percentage, "%"},
    {"Current Distance", get_current_m, "km"}
};

static bool goal_reached = false; //to run buzzer
static bool count_buzzer = false; // enable ticks for the buzzer to be counted
static uint8_t buzzer_timer = 0; //ticks for buzzer to turn off
// ------------------------------------------------------------------------

// ----------------------- SET GOAL ---------------------------------------
static bool set_goal_check = false; //toggle for 
void start_set_goal_check(void) {
	// checks if the joystick is in the goal progress state
	if (current_state == STATE_GOAL_PROGRESS) {
		set_goal_check = true;
	} else {
		set_goal_check = false;
	}
}

static bool bool_set_goal = false;
void enter_set_goal(void) { 
	// enters the set get state when the joystick is pressed 
	if (current_state == STATE_GOAL_PROGRESS && set_goal_check) {
		bool_set_goal = false;
		current_state = SET_GOAL;
	}
}

int16_t percentage_to_steps(uint8_t percentage) {
    // Clamp percentage to 0-100, clamps for any user input as pot manager already clamps
    if (percentage > 100) {
        percentage = 100;
    }

    // Calculate raw mapped value between MIN and MAX
    uint32_t value = MIN_GOAL + ((MAX_GOAL - MIN_GOAL) * percentage + 50) / 100; // Adding 50 for rounding

    // Round to nearest STEP_SIZE
    value = ((value + (STEP_SIZE / 2)) / STEP_SIZE) * STEP_SIZE;

    // Clamp result to MIN-MAX again after rounding
    if (value < MIN_GOAL) {
        value = MIN_GOAL;
    } else if (value > MAX_GOAL) {
        value = MAX_GOAL;
    }

    return (int16_t)value;
}


void exit_save_set_goal(void) {
	// joystick has been held for longer than 1s so update the goal

	if (current_state == SET_GOAL) {
		if (bool_set_goal) {
			current_state = STATE_GOAL_PROGRESS;
			set_step_goal(percentage_to_steps(get_pot_percentage())); //set the new goal
		}
		bool_set_goal = true;
		goal_reached = false;
	}
}
void exit_set_goal(void) {
	// exit goal state, joystick hasn't been held for over a second
	if (current_state == SET_GOAL) {
		if (bool_set_goal) {
			current_state = STATE_GOAL_PROGRESS;
		}
		bool_set_goal = true;
	}
}
// -------------------------------------------------------------------------

// ------------------------ TEST STATE -------------------------------
static state_t previous_state = STATE_CURRENT_STEPS;
void toggle_test_state(void) {
	// enters the test state after the button has been double pressed
	if (current_state != SET_GOAL) {
		if (current_state != TEST) {
			previous_state = current_state;
			current_state = TEST;
		} else {
			current_state = previous_state;
		}
	}
}

void test_task_execute(void) {
	// increments the step count by the amount of joystick movement
	uint8_t up_pct = up_percentage();
	uint8_t down_pct = down_percentage();
	int16_t increment_value = 0;

	
	if (up_pct) {
		increment_value = up_pct*TEST_MODE_MULTIPLIER;
	} else if (down_pct) {
		increment_value = -1*down_pct*TEST_MODE_MULTIPLIER;
	}
	// check if the increment value is valid and within the goal otherwise set steps to the step goal
	if (increment_value) {
		if ((get_current_steps() + increment_value) <= get_step_goal()) {
			increment_step(increment_value, true);
		} else if ((get_current_steps() + increment_value) <= get_current_steps()) {
			increment_step(increment_value, true);
		} else if (get_current_steps() < get_step_goal() && (get_current_steps() + increment_value) > get_step_goal()){
			set_current_steps(get_step_goal());
		}
	}
}

// -------------------------------------------------------------------------


// ------------------------- NORMAL STATE OPERATION ---------------------
state_t get_current_state(void) {
	// getter function for the current state
	return current_state;
}

void change_state_forward(void) {
	// moves the state up the list of states
    current_state = (current_state + 1) % NUM_STATES;
}

void change_state_backward(void) {
		// moves the state down the list of states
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
        // Toggle between kilometers and yards
        if (strcmp(state_info[current_state].unit, "km") == 0) {
        	state_info[current_state].unit = "yd";
        	state_info[current_state].get_value = get_current_steps;
        } else {
        	state_info[current_state].unit = "km";
        	state_info[current_state].get_value = get_current_m;
        }
    }
}
// -------------------------------------------------------------------------

// -------------------------- STEP INCREMENT -------------------------------
void increment_step(int16_t incrementation, bool override) {
	// increments the step count by the amount of joystick movement with an override to prevent steps increasing in test mode
	if (current_state < NUM_STATES || override) {
		set_current_steps(get_current_steps() + incrementation);
	}
}

// --------------------------- BUZZER CHECKING ------------------------------
void check_goal(void) {
	// cheks if the goal has been reached and if so, plays the buzzer
	if (get_current_steps() < get_step_goal()) {
		goal_reached = false;
	} else {
		// so it only plays the buzzer once when the goal is reached
		if (!goal_reached) {
			buzzer_execute();
			count_buzzer = true;
			buzzer_timer = 0;
		}
		goal_reached = true;


	}
}


// --------------------------------------------------------------------------

//--------------------------- JOYSTICK INPUTS -------------------------------
// bools to prevent multiple state changes at once
static bool changed_state_right = false;
static bool changed_state_left = false;
static bool changed_unit = false;

static uint8_t test_delay = 0;

void state_task_execute(void) {
	// changes the states depending on which way the joystick has been moved
	if (current_state < NUM_STATES) {

		check_goal();
		if (goal_reached && count_buzzer) {
			buzzer_timer += 1;
		}
		if (buzzer_timer > 5) {
			buzzer_stop();
			count_buzzer = false;
		}

		if (right_percentage() > 74) {
			if (!changed_state_right) {
				changed_state_right = true;
				change_state_forward();
			}

		} else {
			changed_state_right = false;
		}

		if (left_percentage() > 74) {
			if (!changed_state_left) {
				changed_state_left = true;
				change_state_backward();
			}

		} else {
			changed_state_left = false;
		}

		if (up_percentage() > 74) {
			if (!changed_unit) {
				changed_unit = true;
				change_unit();
			}

		} else {
			changed_unit = false;
		}
	} else if (current_state == TEST) {
		if (test_delay > 1) {
			test_delay = 0;
			test_task_execute();
		}
		test_delay++;
	}

}

// -------------------------------------------------------------------------


// ----------------------------WRITING TO SCREEN------------------------------------
static char x_buffer[LINE_BUF * MAX_LINES] = {0};
print_lines_t parse_current_state(void) {
	// to write the current data to the screen
	if (current_state < NUM_STATES) {
		// do maths for when the distance travelled is in kms
		if (current_state == STATE_DISTANCE_TRAVELLED && strcmp(state_info[current_state].unit, "km") == 0) {
			uint8_t m_rounded = (state_info[current_state].get_value() % 1000)/10;
			uint8_t km = state_info[current_state].get_value()/1000;
			memset(x_buffer, 0, sizeof(x_buffer));
			snprintf(x_buffer, sizeof(x_buffer), "%s:\n%u.%02u %s", state_info[current_state].title,km, m_rounded, state_info[current_state].unit);
			return parse_lines(x_buffer);
			//		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);

		// otherwise just return the line as normal
		} else if (current_state == STATE_GOAL_PROGRESS) {
			memset(x_buffer, 0, sizeof(x_buffer));
			snprintf(x_buffer, sizeof(x_buffer), "%s:\n%u %s of %-5d", state_info[current_state].title, state_info[current_state].get_value(), state_info[current_state].unit, get_step_goal());
			return parse_lines(x_buffer);
		} else {
			memset(x_buffer, 0, sizeof(x_buffer));
			snprintf(x_buffer, sizeof(x_buffer), "%s:\n%u %s", state_info[current_state].title, state_info[current_state].get_value(), state_info[current_state].unit);
			return parse_lines(x_buffer);
			// HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
		}

	} else if (current_state == SET_GOAL){
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "Current Goal:\n%u steps\nNew Goal:\n%u",get_step_goal(),percentage_to_steps(get_pot_percentage()));
		return parse_lines(x_buffer);

	} else if (current_state == TEST) {
		memset(x_buffer, 0, sizeof(x_buffer));
		snprintf(x_buffer, sizeof(x_buffer), "TEST STATE\nSteps:%5u", get_current_steps());
		return parse_lines(x_buffer);

	} else {
		return parse_lines("Not a State");
	}
}


