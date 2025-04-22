/*
 * adc_manager.h
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#ifndef INC_ADC_MANAGER_H_
#define INC_ADC_MANAGER_H_
#include "stdint.h" // For uint16_t

void adc_task_execute(void);
const uint16_t get_joystick_x_pos(void);
const uint16_t get_joystick_y_pos(void);
const uint16_t get_potentiometer_position(void);


#endif /* INC_ADC_MANAGER_H_ */
