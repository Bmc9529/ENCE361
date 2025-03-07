/*
 * button_manager.h
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */

#ifndef INC_BUTTON_MANAGER_H_
#define INC_BUTTON_MANAGER_H_

#define BUTTON_TASK_FREQUENCY_HZ 50

void button_task_init(void);
void button_task_execute(void);


#endif /* INC_BUTTON_MANAGER_H_ */
