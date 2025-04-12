/*
 * screen.h
 *
 *  Created on: Mar 13, 2025
 *      Author: bmc200
 */

#ifndef INC_SCREEN_H_
#define INC_SCREEN_H_

#define MAX_LINES 7
#define LINE_LEN  18  // Visible characters
#define LINE_BUF  19  // +1 for null terminator

#include <stdio.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    const char* lines[MAX_LINES][LINE_BUF];  // Array of strings (null-terminated char arrays)
    uint8_t num_lines;    // Number of lines
} print_lines_t;


void screen_task_init(void);
void screen_task_execute(void);
print_lines_t parse_lines(char* buffer);

#endif /* INC_SCREEN_H_ */
