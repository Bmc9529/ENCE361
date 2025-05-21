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
#include "steps.h"
#include "rgb.h"


// Set base ticks
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

// Set frequencies for each task
#define BLINKY_TASK_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 100
#define ADC_TASK_FREQUENCY_HZ 25
#define SCREEN_TASK_FREQUENCY_HZ 6
#define STATE_TASK_FREQUENCY_HZ 10
#define FILTER_TASK_FREQUENCY_HZ 200
//#define UART_TASK_FREQUENCY_HZ 200

// Calculate number of ticks for each task
#define BLINKY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_TASK_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define ADC_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/ADC_TASK_FREQUENCY_HZ)
#define SCREEN_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/SCREEN_TASK_FREQUENCY_HZ)
#define STATE_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/STATE_TASK_FREQUENCY_HZ)
#define FILTER_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/FILTER_TASK_FREQUENCY_HZ)
//#define UART_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/UART_TASK_FREQUENCY_HZ)

// Set tick counters
static uint32_t blinkyTaskNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t adcTaskNextRun = 0;
static uint32_t screenTaskNextRun = 0;
static uint32_t stateTaskNextRun = 0;
static uint32_t filterTaskNextRun = 0;
//static uint32_t uartTaskNextRun = 0;

// task initialisation 
void tasks_init(){
	button_task_init();
	screen_task_init();
	accelerometer_init();
	init_filter();
	rgb_colour_all_on();

	// sets the next run ticks value
	blinkyTaskNextRun = HAL_GetTick() + BLINKY_TASK_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	adcTaskNextRun = HAL_GetTick() + ADC_TASK_PERIOD_TICKS;
	screenTaskNextRun = HAL_GetTick() + SCREEN_TASK_PERIOD_TICKS;
	stateTaskNextRun = HAL_GetTick() + STATE_TASK_PERIOD_TICKS;
	filterTaskNextRun = HAL_GetTick() + FILTER_TASK_PERIOD_TICKS;
//	uartTaskNextRun = HAL_GetTick() + UART_TASK_PERIOD_TICKS;
}

// ###### Testing stuff #######
//#include "usart.h" // Needed for usart toggle to send data
// ############################

void pacer_execute(void){
	// runs all the tasks at their set frequencies
	uint32_t ticks = HAL_GetTick();
	if(ticks > blinkyTaskNextRun) {
		blinky_task_execute();
		step_led_control();
		blinkyTaskNextRun += BLINKY_TASK_PERIOD_TICKS;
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
		if (ticks > 2000) {
			check_for_step();
		}
		filterTaskNextRun += FILTER_TASK_PERIOD_TICKS;
	}
//	if (ticks > uartTaskNextRun) {
//		// #################### TESTING STUFF
//		if (get_usart_toggle()){
//			char x_buffer[30] = {0};
//			snprintf(x_buffer, sizeof(x_buffer), "M: %10lu\r\n", get_mag());
//			HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
//
////			char x_buffer[32] = {0};
////			snprintf(x_buffer, sizeof(x_buffer), "X: %5d, Y: %5d, Z: %5d\r\n", get_x_acc(), get_y_acc(), get_z_acc());
////			HAL_UART_Transmit(&huart2,(const uint8_t *)x_buffer,sizeof(x_buffer),1000);
//
//
//		}
//		// #################################
//		uartTaskNextRun += UART_TASK_PERIOD_TICKS;
//	}

	if (ticks > screenTaskNextRun) {
		screen_task_execute();
		screenTaskNextRun += SCREEN_TASK_PERIOD_TICKS;
	}

	if (ticks > stateTaskNextRun) {
		state_task_execute();
		stateTaskNextRun += STATE_TASK_PERIOD_TICKS;
	}
}

