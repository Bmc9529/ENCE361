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
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"

void screen_task_init(void){
	ssd1306_Init();
	ssd1306_SetCursor(0,0); // sets the position of top left pixel for drawing
//	ssd1306_WriteString("Hello World!", Font_7x10, White);
}


void screen_task_execute(void){
	const uint16_t* adc_values = get_joystick_positions();
	char write_buffer[40] = {0};
//	ssd1306_Fill(Black); Super expensive so try to avoid
	ssd1306_SetCursor(0,0);
	snprintf(write_buffer, sizeof(write_buffer), "X pos: %4u", adc_values[1]);
	ssd1306_WriteString(write_buffer, Font_7x10, White);
	ssd1306_SetCursor(0,10);
	snprintf(write_buffer, sizeof(write_buffer), "Y pos: %4u", adc_values[0]);
	ssd1306_WriteString(write_buffer, Font_7x10, White);
	ssd1306_UpdateScreen();
	HAL_UART_Transmit(&huart2,write_buffer,sizeof(write_buffer),1000);
}


