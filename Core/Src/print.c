/*
 * print.c
 *
 *  Created on: Apr 21, 2025
 *      Author: bmc200
 */
#include "print.h"


print_lines_t parse_lines(char* buffer) {
    // parses a buffer of text into lines to display on the screen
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
