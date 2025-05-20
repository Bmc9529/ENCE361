/*
 * button_manager.h
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */

#ifndef INC_BUTTON_MANAGER_H_
#define INC_BUTTON_MANAGER_H_

#include <stdint.h> // for uin8_t

// initializes the buttons
void button_task_init(void);

void button_task_execute(void);
uint8_t get_usart_toggle(void);

#endif /* INC_BUTTON_MANAGER_H_ */
