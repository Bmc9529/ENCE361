/*
 * steps.h
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#ifndef INC_STEPS_H_
#define INC_STEPS_H_
#include <stdint.h>


void step_init(void);

// Setter Functions
void set_step_goal(uint16_t steps);
void set_current_steps(uint16_t steps);
void set_current_distance(uint16_t distance);

//Getter Functions
uint16_t get_step_goal(void);
uint16_t get_current_steps(void);
uint16_t get_current_distance(void);


#endif /* INC_STEPS_H_ */
