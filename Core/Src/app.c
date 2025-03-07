/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "app.h"
#include "ld1_blinker.h"
#include "button_manager.h"
#include "joystick_manager.h"

/* TASK SCHEDULER CODE BEGIN */
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define BLINKY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_TASK_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)

static uint32_t blinkyTaskNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t joystickTaskNextRun = 0;
/* TASK SCHEDULER CODE END */


void app_main(void){
	button_task_init();
	blinkyTaskNextRun = HAL_GetTick() + BLINKY_TASK_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	joystickTaskNextRun = HAL_GetTick() + JOYSTICK_TASK_PERIOD_TICKS;

	while (1){
		uint32_t ticks = HAL_GetTick();
		  if(ticks > blinkyTaskNextRun) {
			  blinky_task_execute();
			  blinkyTaskNextRun += BLINKY_TASK_PERIOD_TICKS;
		  }

		  if (ticks > buttonTaskNextRun) {
			  button_task_execute();
			  buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;
		  }

		  if (ticks > joystickTaskNextRun) {
			  joystick_task_execute();
			  joystickTaskNextRun += JOYSTICK_TASK_PERIOD_TICKS;
		  }
	}
}

