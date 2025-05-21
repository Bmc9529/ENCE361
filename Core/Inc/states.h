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


void start_set_goal_check(void); //checks if in goal progress state
void enter_set_goal(void); //enter set goal state
void exit_save_set_goal(void); //saves the goal 
void exit_set_goal(void); // doesn't save the goal 

void toggle_test_state(void); // enters the test state

state_t get_current_state(void); //getter for the current state
void change_state_forward(void); //moves forward through the state enum
void change_state_backward(void); //moves backward through the state enum
void change_unit(void); //changes the unit displayed

void increment_step(int16_t incrementation, bool override); //increments the step count

void state_task_execute(void); // changes the state

print_lines_t parse_current_state(void); //display the current state on the screen



#endif /* INC_STATES_H_ */
