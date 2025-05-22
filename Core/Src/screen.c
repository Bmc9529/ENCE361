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


void screen_task_init(void){
	// Initialize the screen
	ssd1306_Init();
	ssd1306_SetCursor(0,0); // sets the position of top left pixel for drawing
}

// Runs at 6Hz
void screen_task_execute(void){
	// display 
	char write_buffer[LINE_BUF] = {0}; // What gets written to the screen

	print_lines_t lines = parse_current_state();
	// Loop through the array and print values
	for (uint8_t i = 0; i < MAX_LINES; i++) {
		if (i < lines.num_lines) {
			// print the data for each line
			ssd1306_SetCursor(0,10*i);
			snprintf(write_buffer, sizeof(write_buffer), "%-*s", LINE_LEN, lines.lines[i]);
			ssd1306_WriteString(write_buffer, Font_7x10, White);
		} else {
			// print empty lines
			ssd1306_SetCursor(0,10*i);
			snprintf(write_buffer, sizeof(write_buffer), "%-*s", LINE_LEN, "");
			ssd1306_WriteString(write_buffer, Font_7x10, White);
		}
	}
	ssd1306_UpdateScreen();
}

