/*
 * steps.h
 *
 *  Created on: Apr 9, 2025
 *      Author: bmc200
 */

#ifndef INC_STEPS_H_
#define INC_STEPS_H_

#include <stdint.h> // For uint16_t

#define MAX_GOAL 15000
#define MIN_GOAL 500
#define STEP_SIZE 500

// Setter Functions
void set_step_goal(int16_t steps);
void set_current_steps(int16_t steps);
void step_led_control(void);
void check_for_step(void);

//Getter Functions
int16_t get_step_goal(void);
int16_t get_current_steps(void);
int16_t get_current_percentage(void);
int16_t get_current_m(void); // Dont need a get yards as 1 step = 1 yard

#endif /* INC_STEPS_H_ */
