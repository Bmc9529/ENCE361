/*
 * screen.c
 *
 *  Created on: Mar 13, 2025
 *      Author: bmc200
 */
#include "screen.h"
#include "usart.h"
#include "joystick_manager.h"
#include "button_manager.h"
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "states.h"


void screen_task_init(void){
	ssd1306_Init();
	ssd1306_SetCursor(0,0); // sets the position of top left pixel for drawing
}

static char write_buffer[25] = {0}; // What gets written to the screen
static char x_buffer[11] = {0};
static char y_buffer[11] = {0};


void screen_task_execute(void){
	const uint16_t* adc_values = get_joystick_positions();

	print_lines_t lines = display_current_state();
//	ssd1306_Fill(Black); //Super expensive so try to avoid
	// Loop through the array and print values
	for (uint8_t i = 0; i < lines.num_lines; i++) {
		ssd1306_SetCursor(0,10*i);
		snprintf(write_buffer, sizeof(write_buffer), "%s",  lines.lines[i]);
		ssd1306_WriteString(write_buffer, Font_7x10, White);
	}
	ssd1306_UpdateScreen();

//
//	ssd1306_SetCursor(0,10);
//	snprintf(write_buffer, sizeof(write_buffer), "Y: %-5s %3u%%\r\n",  position, percentage);
//	ssd1306_WriteString(write_buffer, Font_7x10, White);


	if (get_usart_toggle()){
		snprintf(x_buffer, sizeof(x_buffer), "X: %4u\r\n", adc_values[1]);
		snprintf(y_buffer, sizeof(y_buffer), "Y: %4u\r\n", adc_values[0]);
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
		HAL_UART_Transmit(&huart2,(const uint8_t *)y_buffer,sizeof(y_buffer),1000);
	}
}


