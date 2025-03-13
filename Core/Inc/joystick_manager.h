/*
 * joystick_manager.h
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */

#ifndef INC_JOYSTICK_MANAGER_H_
#define INC_JOYSTICK_MANAGER_H_

void joystick_task_execute(void);
const uint16_t* get_joystick_positions(void);

#endif /* INC_JOYSTICK_MANAGER_H_ */
