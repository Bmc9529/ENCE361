/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "rgb.h"


void app_main(void){
	rgb_colour_all_on();
	while (1){
//		HAL_Delay(200);
//		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

//		if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11)){
//			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_RESET);
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);
//		} else {
//			HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_SET);
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);
//		}
		if (HAL_GPIO_ReadPin(SW1_GPIO_Port, SW1_Pin)){
			rgb_led_on(RGB_UP);
		} else {
			rgb_led_off(RGB_UP);
		}

		if (HAL_GPIO_ReadPin(SW2_GPIO_Port, SW2_Pin)){
			rgb_led_on(RGB_DOWN);
		} else {
			rgb_led_off(RGB_DOWN);
		}

//		if (HAL_GPIO_ReadPin(SW3_GPIO_Port, SW3_Pin)){
//			rgb_led_on(RGB_RIGHT);
//		} else {
//			rgb_led_off(RGB_RIGHT);
//		}

		if (!HAL_GPIO_ReadPin(SW4_GPIO_Port, SW4_Pin)){
			rgb_led_on(RGB_LEFT);
		} else {
			rgb_led_off(RGB_LEFT);
		}
	}
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	static int count = 0;
	if (GPIO_Pin & GPIO_PIN_10)
	{
		count++;
		rgb_led_toggle(RGB_RIGHT);
	}
}
