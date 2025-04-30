/*
 * states.h
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#ifndef INC_STATES_H_
#define INC_STATES_H_

#include "print.h" // For print_lines_t and parsing lines
#include <stdint.h>
#include <stdbool.h> // for exiting set goal

// State definition
typedef enum {
    STATE_CURRENT_STEPS,
    STATE_GOAL_PROGRESS,
    STATE_DISTANCE_TRAVELLED,
    NUM_STATES,
	SET_GOAL,
	TEST
} state_t;

state_t get_current_state(void);

void start_set_goal_check(void);
void enter_set_goal(void);
void exit_save_set_goal(void);
void exit_set_goal(void);

void toggle_test_state(void);

void change_state_forward(void);
void change_state_backward(void);
void change_unit(void);

void increment_step(int16_t incrementation, bool override);

void state_task_execute(void);

print_lines_t parse_current_state(void);



#endif /* INC_STATES_H_ */
