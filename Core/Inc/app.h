/*
 * app.h
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */

#ifndef INC_APP_H_
#define INC_APP_H_

// Setter Functions
void set_step_goal(uint16_t steps);
void set_current_steps(uint16_t steps);
void set_current_distance(uint16_t distance);

//Getter Functions
uint16_t get_step_goal(void);
uint16_t get_current_steps(void);
uint16_t get_current_distance(void);

void app_main(void);


#endif /* INC_APP_H_ */
