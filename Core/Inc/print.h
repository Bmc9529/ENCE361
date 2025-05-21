/*
 * print.h
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */

#ifndef INC_PRINT_H_
#define INC_PRINT_H_

#include <stdio.h> 
#include <string.h> // for strlen() in parselines
#include <stdint.h> // for uint

#define MAX_LINES 5  // number of lines on the display
#define LINE_LEN  18  // Visible characters
#define LINE_BUF  (LINE_LEN + 1)  // +1 for null terminator


typedef struct {
    char lines[MAX_LINES][LINE_BUF];  // Array of strings (null-terminated char arrays)
    uint8_t num_lines;    // Number of lines
} print_lines_t;

typedef struct {
    char* title;                         // Name of the state (e.g., "Current Steps")
    int16_t (*get_value)(void);          // Function to get the value to display for this state
    char* unit;                          // Units to display for this state (e.g., "steps", "meters")
} print_info_t;

// parse the lines 
print_lines_t parse_lines(char* buffer);



#endif /* INC_PRINT_H_ */
