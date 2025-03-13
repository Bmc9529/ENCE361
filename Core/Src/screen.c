/*
 * screen.c
 *
 *  Created on: Mar 13, 2025
 *      Author: bmc200
 */

#include "gpio.h"
#include "ssd1306.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"

void screen_task_init(void){
	ssd1306_Init();
	ssd1306_SetCursor(0,0);
	ssd1306_WriteString("Hello World!", Font_7x10, White);
}

void screen_task_execute(void){
	ssd1306_UpdateScreen();
}

