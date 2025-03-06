/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "rgb.h"
#include "buttons.h"


void app_main(void){
	rgb_colour_all_on();
	buttons_init();
	while (1){
		buttons_update();
		HAL_Delay(20);
//		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

//		if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11)){
//			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_RESET);
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);
//		} else {
//			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_SET);
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);
//		}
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
}
