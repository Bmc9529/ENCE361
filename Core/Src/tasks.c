/*
 * pacer.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */

#include "tasks.h"
#include "gpio.h" //includes main to include the pin defs
#include "ld1_blinker.h" //Blinky task
#include "button_manager.h" //Button task
#include "adc_manager.h" //ADC task
#include "screen.h" //Screen task
#include "states.h" //States task
#include "acceleration_manager.h"
#include "filter.h"
#include "steps.h"
#include "rgb.h"


// Set base ticks
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

// Set frequencies for each task
#define LIGHTING_TASK_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 100
#define ADC_TASK_FREQUENCY_HZ 25
#define SCREEN_TASK_FREQUENCY_HZ 6
#define STATE_TASK_FREQUENCY_HZ 10
#define FILTER_TASK_FREQUENCY_HZ 200

// Calculate number of ticks for each task
#define LIGHTING_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/LIGHTING_TASK_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define ADC_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/ADC_TASK_FREQUENCY_HZ)
#define SCREEN_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/SCREEN_TASK_FREQUENCY_HZ)
#define STATE_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_TASK_FREQUENCY_HZ)
#define FILTER_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/FILTER_TASK_FREQUENCY_HZ)
// Set tick counters
static uint32_t lightingTaskNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t adcTaskNextRun = 0;
static uint32_t screenTaskNextRun = 0;
static uint32_t stateTaskNextRun = 0;
static uint32_t filterTaskNextRun = 0;

// task initialisation 
void tasks_init(){
	button_task_init();
	screen_task_init();
	accelerometer_init();
	init_filter();
	// For the lights to indicate the percentage of steps
	rgb_led_all_off();
	rgb_colour_all_on(); 

	// sets the next run ticks value
	lightingTaskNextRun = HAL_GetTick() + LIGHTING_TASK_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	adcTaskNextRun = HAL_GetTick() + ADC_TASK_PERIOD_TICKS;
	screenTaskNextRun = HAL_GetTick() + SCREEN_TASK_PERIOD_TICKS;
	stateTaskNextRun = HAL_GetTick() + STATE_TASK_PERIOD_TICKS;
	filterTaskNextRun = HAL_GetTick() + FILTER_TASK_PERIOD_TICKS;
//	uartTaskNextRun = HAL_GetTick() + UART_TASK_PERIOD_TICKS;
}

void pacer_execute(void){
	// runs all the tasks at their set frequencies
	uint32_t ticks = HAL_GetTick();
	if(ticks > lightingTaskNextRun) {
		blinky_task_execute();
		step_led_control();
		lightingTaskNextRun += LIGHTING_TASK_PERIOD_TICKS;
	}

	if (ticks > buttonTaskNextRun) {
		button_task_execute();
		buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;
	}

	if (ticks > adcTaskNextRun) {
		adc_task_execute();
		adcTaskNextRun += ADC_TASK_PERIOD_TICKS;
	}

	if (ticks > filterTaskNextRun) {
		read_accelerometer();
		MA_update_filter(X_ACC, get_x_acc());
		MA_update_filter(Y_ACC, get_y_acc());
		MA_update_filter(Z_ACC, get_z_acc());
		// Delay before checking for step to allow for the filter to settle
		if (ticks > 500) {
			check_for_step();
		}
		filterTaskNextRun += FILTER_TASK_PERIOD_TICKS;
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

