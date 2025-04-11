/*
 * pacer.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */

#include "gpio.h"
#include "ld1_blinker.h"
#include "button_manager.h"
#include "joystick_manager.h"
#include "screen.h"
#include "states.h"


#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define BLINKY_TASK_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 65
#define JOYSTICK_TASK_FREQUENCY_HZ 25
#define SCREEN_TASK_FREQUENCY_HZ 6
#define STATE_TASK_FREQUENCY_HZ 4

#define BLINKY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_TASK_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)
#define SCREEN_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/SCREEN_TASK_FREQUENCY_HZ)
#define STATE_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_TASK_FREQUENCY_HZ)


static uint32_t blinkyTaskNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t joystickTaskNextRun = 0;
static uint32_t screenTaskNextRun = 0;
static uint32_t stateTaskNextRun = 0;

void tasks_init(){
	button_task_init();
	screen_task_init();

	blinkyTaskNextRun = HAL_GetTick() + BLINKY_TASK_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	joystickTaskNextRun = HAL_GetTick() + JOYSTICK_TASK_PERIOD_TICKS;
	screenTaskNextRun = HAL_GetTick() + SCREEN_TASK_PERIOD_TICKS;
	stateTaskNextRun = HAL_GetTick() + STATE_TASK_PERIOD_TICKS;
}

void pacer_execute(void){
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
	if (ticks > screenTaskNextRun) {
		screen_task_execute();
		screenTaskNextRun += SCREEN_TASK_PERIOD_TICKS;
	}
	if (ticks > stateTaskNextRun) {
		state_task_execute();
		stateTaskNextRun += STATE_TASK_PERIOD_TICKS;
	}
}
