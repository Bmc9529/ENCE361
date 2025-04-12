/*
 * adc_manager.h
 *
 *  Created on: Apr 12, 2025
 *      Author: bmc200
 */

#ifndef INC_ADC_MANAGER_H_
#define INC_ADC_MANAGER_H_
#include "stdint.h"

void adc_task_execute(void);
const uint16_t* get_joystick_positions(void);
const uint16_t get_potentiometer_positions(void);



#endif /* INC_ADC_MANAGER_H_ */
