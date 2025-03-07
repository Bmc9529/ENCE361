/*
 * button_manager.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "buttons.h"
#include "rgb.h"

void button_task_init(void){
	rgb_colour_all_on();
	buttons_init();
}

void button_task_execute(void) {

	buttons_update();
	if (buttons_checkButton(UP) == PUSHED){
		rgb_led_toggle(RGB_UP);
	}

	if (buttons_checkButton(DOWN) == PUSHED){
		rgb_led_toggle(RGB_DOWN);
	}

	if (buttons_checkButton(RIGHT) == PUSHED){
		rgb_led_toggle(RGB_RIGHT);
	}

	if ((buttons_checkButton(LEFT) == PUSHED)){
		rgb_led_toggle(RGB_LEFT);
	}
}


