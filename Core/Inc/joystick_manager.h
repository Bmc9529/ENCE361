/*
 * joystick_manager.h
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#ifndef INC_JOYSTICK_MANAGER_H_
#define INC_JOYSTICK_MANAGER_H_


#include <stdint.h> // For uint8_t

// returns the percentage of joystick movement in each direction
uint8_t left_percentage(void);
uint8_t right_percentage(void);
uint8_t up_percentage(void);
uint8_t down_percentage(void);



#endif /* INC_JOYSTICK_MANAGER_H_ */
