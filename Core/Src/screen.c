/*
 * screen.c
 *
 *  Created on: Mar 13, 2025
 *      Author: bmc200
 */
#include "screen.h"
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "states.h" // For parsing current state to get lines to print
#include "print.h" // For print lines and line len/buff definitions

// ###### Testing stuff #######
#include "usart.h" // Needed for usart toggle to send data
#include "button_manager.h" // Needed for get_usart_toggle()
#include "adc_manager.h" // Needed to get raw positions for usart transmission
#include "acceleration_manager.h" // for testing if the accelerometer is sending data
#include "filter.h"
// ############################


void screen_task_init(void){
	ssd1306_Init();
	ssd1306_SetCursor(0,0); // sets the position of top left pixel for drawing
}

void screen_task_execute(void){
	char write_buffer[LINE_BUF] = {0}; // What gets written to the screen

	print_lines_t lines = parse_current_state();
	// Loop through the array and print values
	for (uint8_t i = 0; i < MAX_LINES; i++) {
		if (i < lines.num_lines) {
			ssd1306_SetCursor(0,10*i);
			snprintf(write_buffer, sizeof(write_buffer), "%-*s", LINE_LEN, lines.lines[i]);
			ssd1306_WriteString(write_buffer, Font_7x10, White);
		} else {
			ssd1306_SetCursor(0,10*i);
			snprintf(write_buffer, sizeof(write_buffer), "%-*s", LINE_LEN, "");
			ssd1306_WriteString(write_buffer, Font_7x10, White);
		}
	}
	ssd1306_UpdateScreen();

	// ########### Testing stuff ###########
	if (get_usart_toggle()){
		char x_buffer[40] = {0};
		snprintf(x_buffer, sizeof(x_buffer), "X: %d, Z: %d, Y: %d\r\n", filter_buffer(X_ACC, get_x_acc()), filter_buffer(Z_ACC, get_z_acc()), filter_buffer(Y_ACC, get_y_acc()));
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);

//		char y_buffer[11] = {0};
//		snprintf(y_buffer, sizeof(y_buffer), "Y: %4u\r\n", get_joystick_y_pos());
//		HAL_UART_Transmit(&huart2,(const uint8_t *)y_buffer,sizeof(y_buffer),1000);
	}
	// ####################################
}

