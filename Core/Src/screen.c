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

print_lines_t parse_lines(char* buffer) {
    print_lines_t result = { .num_lines = 0 };
    char* line_start = buffer;

    while (*line_start != '\0' && result.num_lines < MAX_LINES) {
        char* newline = strchr(line_start, '\n');
        uint8_t len = (newline) ? (uint8_t)(newline - line_start) : strlen(line_start);

        // If the line is too long, replace with error message
        if (len > LINE_LEN) {
        	// Copy actual line content
			strcpy(result.lines[result.num_lines], "Too long");
			result.lines[result.num_lines][LINE_BUF] = '\0';

        } else {
            // Copy actual line content
            strncpy(result.lines[result.num_lines], line_start, len);
            result.lines[result.num_lines][LINE_BUF] = '\0';
        }

        result.num_lines++;

        if (!newline) break;
        line_start = newline + 1;  // Move past '\n'
    }

    return result;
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
		snprintf(write_buffer, sizeof(write_buffer), "%-*s", LINE_LEN, lines.lines[i]);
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


