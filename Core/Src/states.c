/*
 * states.c
 *
 *  Created on: Apr 11, 2025
 *      Author: bmc200
 */

#include "states.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "usart.h"
#include "steps.h"

typedef struct {
    char* name;
    uint16_t (*get_value)(void);
} print_info_t; //The Text and function for value to display, one line

typedef struct linked_list{
	print_info_t *display_data; //an array that holds each line
    uint8_t lines;
	struct linked_list* next;
	struct linked_list* prev;
} linked_list_t; //A linked list that holds a pointer to an array for dealing with multiple lines


static linked_list_t element = {
        .display_data = (void *)(print_info_t[]) { {.name="Steps:",.get_value=get_current_steps},{.name="Distance:",.get_value=get_current_distance}
        },
        .lines = 2,
        .next = 0,
        .prev = 0
};



static char x_buffer[40] = {0};

void testusart(void) {
	for (size_t i = 0; i < element.lines; i++) {
		snprintf(x_buffer, sizeof(x_buffer), "%s %5u\r\n",  element.display_data[i].name, element.display_data[i].get_value());
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	}
}



