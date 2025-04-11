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

linked_list_t create(print_info_t* print_lines, uint8_t num_elements) {
    linked_list_t linked_list = {0};  // Initialize to zero

    linked_list.display_data = print_lines;
    linked_list.lines = num_elements;
    linked_list.next = NULL;
    linked_list.prev = NULL;

    return linked_list;
}

static print_info_t print_info_array[] = {
		{.name="Steps:",.get_value=get_current_steps},
		{.name="Distance:",.get_value=get_current_distance}
};

static uint8_t num_elements = sizeof(print_info_array) / sizeof(print_info_array[0]);

static linked_list_t current_steps = create(print_info_array, num_elements);

linked_list_t goal_progress = {
        .display_data = (void *)(print_info_t[]) { {.name="Steps:",.get_value=get_current_steps},{.name="Distance:",.get_value=get_current_distance}
        },
        .lines = 2,
        .next = NULL,
        .prev = NULL
};

linked_list_t distance_travelled = {
        .display_data = (void *)(print_info_t[]) { {.name="Steps:",.get_value=get_current_steps},{.name="Distance:",.get_value=get_current_distance}
        },
        .lines = 2,
        .next = NULL,
        .prev = NULL
};



static linked_list_t* mode = &current_steps;


static char x_buffer[40] = {0};

void testusart(void) {
	for (size_t i = 0; i < mode->lines; i++) {
		snprintf(x_buffer, sizeof(x_buffer), "%s %5u\r\n",  mode->display_data[i].name, mode->display_data[i].get_value());
		HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
	}
}



