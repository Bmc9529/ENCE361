/*
 * pacer.c
 *
 *  Created on: Mar 7, 2025
 *      Author: bmc200
 */

#include "gpio.h" //includes main to include the pin defs
#include "ld1_blinker.h" //Blinky task
#include "button_manager.h" //Button task
#include "adc_manager.h" //ADC task
#include "screen.h" //Screen task
#include "states.h" //States task
#include "acceleration_manager.h"
#include "filter.h"


// Set base ticks
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

// Set frequencies for each task
#define BLINKY_TASK_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 100
#define ADC_TASK_FREQUENCY_HZ 25
#define SCREEN_TASK_FREQUENCY_HZ 6
#define STATE_TASK_FREQUENCY_HZ 10
#define FILTER_TASK_FREQUENCY_HZ 40
#define UART_TASK_FREQUENCY_HZ 20

// Calculate number of ticks for each task
#define BLINKY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_TASK_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define ADC_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/ADC_TASK_FREQUENCY_HZ)
#define SCREEN_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/SCREEN_TASK_FREQUENCY_HZ)
#define STATE_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_TASK_FREQUENCY_HZ)
#define FILTER_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/FILTER_TASK_FREQUENCY_HZ)
#define UART_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/UART_TASK_FREQUENCY_HZ)

// Set tick counters
static uint32_t blinkyTaskNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t adcTaskNextRun = 0;
static uint32_t screenTaskNextRun = 0;
static uint32_t stateTaskNextRun = 0;
static uint32_t filterTaskNextRun = 0;
static uint32_t uartTaskNextRun = 0;

// task initialisation 
void tasks_init(){
	button_task_init();
	screen_task_init();
	accelerometer_init();
	init_filter();

	// sets teh next run ticks value
	blinkyTaskNextRun = HAL_GetTick() + BLINKY_TASK_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	adcTaskNextRun = HAL_GetTick() + ADC_TASK_PERIOD_TICKS;
	screenTaskNextRun = HAL_GetTick() + SCREEN_TASK_PERIOD_TICKS;
	stateTaskNextRun = HAL_GetTick() + STATE_TASK_PERIOD_TICKS;
	filterTaskNextRun = HAL_GetTick() + FILTER_TASK_PERIOD_TICKS;
	uartTaskNextRun = HAL_GetTick() + UART_TASK_PERIOD_TICKS;
}

// ###### Testing stuff #######
#include "usart.h" // Needed for usart toggle to send data
#include "button_manager.h" // Needed for get_usart_toggle()
#include "adc_manager.h" // Needed to get raw positions for usart transmission
#include "acceleration_manager.h" // for testing if the accelerometer is sending data
#include "filter.h"
// ############################

void pacer_execute(void){
	uint32_t ticks = HAL_GetTick();
	if(ticks > blinkyTaskNextRun) {
		blinky_task_execute();
		blinkyTaskNextRun += BLINKY_TASK_PERIOD_TICKS;
	}

	if (ticks > buttonTaskNextRun) {
		read_accelerometer();
		button_task_execute();
		buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;
	}

	if (ticks > adcTaskNextRun) {
		adc_task_execute();
		adcTaskNextRun += ADC_TASK_PERIOD_TICKS;
	}

	if (ticks > filterTaskNextRun) {
		MA_update_filter(X_ACC, get_x_acc());
		MA_update_filter(Y_ACC, get_y_acc());
		MA_update_filter(Z_ACC, get_z_acc());
		filterTaskNextRun += FILTER_TASK_PERIOD_TICKS;
	}
	if (ticks > uartTaskNextRun) {
		// #################### TESTING STUFF
		if (get_usart_toggle()){
			char x_buffer[55] = {0};
			snprintf(x_buffer, sizeof(x_buffer), "X: %6d, Z: %6d, Y: %6d, M: %10lu\r\n", get_average(X_ACC), get_average(Z_ACC), get_average(Y_ACC), get_mag());
			HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);

	//		char y_buffer[11] = {0};
	//		snprintf(y_buffer, sizeof(y_buffer), "Y: %4u\r\n", get_joystick_y_pos());
	//		HAL_UART_Transmit(&huart2,(const uint8_t *)y_buffer,sizeof(y_buffer),1000);
		}
		// #################################
		uartTaskNextRun += UART_TASK_PERIOD_TICKS;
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

