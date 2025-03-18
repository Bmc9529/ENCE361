/*
 * screen.c
 *
 *  Created on: Mar 13, 2025
 *      Author: bmc200
 */

#include <stdio.h>
#include "gpio.h"
#include "usart.h"
#include "joystick_manager.h"
#include "button_manager.h"
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"

void screen_task_init(void){
	ssd1306_Init();
	ssd1306_SetCursor(0,0); // sets the position of top left pixel for drawing
//	ssd1306_WriteString("Hello World!", Font_7x10, White);
}

static char x_buffer[16] = {0};
static char y_buffer[16] = {0};
static char position[6] = {0};


void screen_task_execute(void){
	const uint16_t* adc_values = get_joystick_positions();
//	char write_buffer[40] = {0};
//	ssd1306_Fill(Black); Super expensive so try to avoid
	ssd1306_SetCursor(0,0);
	snprintf(x_buffer, sizeof(x_buffer), "X pos: %4u\r\n", adc_values[1]);
	ssd1306_WriteString(x_buffer, Font_7x10, White);
	ssd1306_SetCursor(0,10);
	snprintf(y_buffer, sizeof(y_buffer), "Y pos: %4u\r\n", adc_values[0]);
	ssd1306_WriteString(y_buffer, Font_7x10, White);
	ssd1306_UpdateScreen();



	if (usart_toggle){
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
		HAL_UART_Transmit(&huart2,(const uint8_t *)y_buffer,sizeof(y_buffer),1000);
	}
}


