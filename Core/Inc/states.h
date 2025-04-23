/*
 * states.h
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#ifndef INC_STATES_H_
#define INC_STATES_H_

#include "print.h" // For print_lines_t and parsing lines

void start_set_goal_check(void);
void enter_set_goal(void);
void exit_save_set_goal(void);
void exit_set_goal(void);

void enter_test(void);
void exit_test(void);

void change_state_forward(void);
void change_state_backward(void);
void change_unit(void);

void state_task_execute(void);

print_lines_t parse_current_state(void);



#endif /* INC_STATES_H_ */
