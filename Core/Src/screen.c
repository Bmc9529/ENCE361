/*
 * screen.c
 *
 *  Created on: Mar 13, 2025
 *      Author: bmc200
 */

#include <stdio.h>
#include <string.h>
#include "usart.h"
#include "joystick_manager.h"
#include "button_manager.h"
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "steps.h"


typedef struct {
    char* name;
    uint16_t (*get_value)(void);
} print_info_t;

//typedef struct linked_list{
//	print_info_t* display_mode;
//	linked_list* next;
//	linked_list* prev;
//} linked_list_t;


static print_info_t print_info_array[] = {
		{.name="Steps:",.get_value=get_current_steps},
		{.name="Distance:",.get_value=get_current_distance}
};

// Get the length of the array
static size_t num_elements = sizeof(print_info_array) / sizeof(print_info_array[0]);
//static size_t max_len = 0;
//for (size_t i = 0; i < num_elements; i++) {
//	size_t len = strlen(print_info_array[i].name);
//	if (len > max_len) {
//		max_len = len;
//	}
//}

#define RIGHT_BAND 2255
#define RIGHT_MIN 480
#define LEFT_BAND 2400
#define LEFT_MAX 4040
#define DOWN_BAND 2315
#define DOWN_MAX 4050
#define UP_BAND 2235
#define UP_MIN 300

void screen_task_init(void){
	ssd1306_Init();
	ssd1306_SetCursor(0,0); // sets the position of top left pixel for drawing
//	ssd1306_WriteString("Hello World!", Font_7x10, White);
}

static char write_buffer[20] = {0}; // What gets written to the screen
static char x_buffer[11] = {0};
static char y_buffer[11] = {0};


void screen_task_execute(void){
	const uint16_t* adc_values = get_joystick_positions();
//	char position[6] = "";
//	uint8_t percentage = 0;
//	ssd1306_Fill(Black); //Super expensive so try to avoid
	// Loop through the array and print values
	for (size_t i = 0; i < num_elements; i++) {
		ssd1306_SetCursor(0,10*i);
//		printf("%-*s: %u\n", (int)max_name_len, print_info_array[i].name, print_info_array[i].get_value());
		snprintf(write_buffer, sizeof(write_buffer), "%s %5u\r\n",  print_info_array[i].name, print_info_array[i].get_value());
		ssd1306_WriteString(write_buffer, Font_7x10, White);
	}
	ssd1306_UpdateScreen();

//	if (adc_values[1] < RIGHT_BAND) {
//		strcpy(position, "Right");
//		if (adc_values[1] > RIGHT_MIN) {
//			percentage = ((RIGHT_BAND - adc_values[1]) * 100) / (RIGHT_BAND - RIGHT_MIN);
//		} else {
//			percentage = 100;
//		}
//
//	} else if (adc_values[1] > LEFT_BAND) {
//		strcpy(position, "Left");
//		if (adc_values[1] < LEFT_MAX) {
//			percentage = ((adc_values[1] - LEFT_BAND) * 100) / (LEFT_MAX - LEFT_BAND);
//		} else {
//			percentage = 100;
//		}
//
//	} else {
//		strcpy(position, "Rest");
//		percentage = 0;
//	}
//	ssd1306_SetCursor(0,0);
//	snprintf(write_buffer, sizeof(write_buffer), "X: %-5s %3u%%\r\n", position, percentage);
//	ssd1306_WriteString(write_buffer, Font_7x10, White);
//
//	if (adc_values[0] < UP_BAND) {
//		strcpy(position, "Up");
//		if (adc_values[0] > UP_MIN) {
//			percentage = ((UP_BAND - adc_values[0]) * 100) / (UP_BAND - UP_MIN);
//		} else {
//			percentage = 100;
//		}
//
//	} else if (adc_values[0] > DOWN_BAND) {
//		strcpy(position, "Down");
//		if (adc_values[0] < DOWN_MAX) {
//			percentage = ((adc_values[0] - DOWN_BAND) * 100) / (DOWN_MAX - DOWN_BAND);
//
//
//		} else {
//			percentage = 100;
//		}
//
//	} else {
//		strcpy(position, "Rest");
//		percentage = 0;
//	}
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


