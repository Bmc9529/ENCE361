/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "rgb.h"
#include "buttons.h"
#include "app.h"
#include "adc.h"

/* TASK SCHEDULER CODE BEGIN */
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define BLINKY_TASK_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 50
#define JOYSTICK_TASK_FREQUENCY_HZ 75

#define BLINKY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_TASK_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)

static uint32_t blinkyTaskNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t joystickTaskNextRun = 0;


void blinky_task_execute(void);
void button_task_execute(void);
void joystick_task_execute(void);
/* TASK SCHEDULER CODE END */


static uint16_t raw_adc[2];

void app_main(void){
	rgb_colour_all_on();
	buttons_init();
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


void blinky_task_execute(void){
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}


void button_task_execute(void) {

	buttons_update();
	if (buttons_checkButton(UP) == PUSHED){
		rgb_led_toggle(RGB_UP);
	}

	if (buttons_checkButton(DOWN) == PUSHED){
		rgb_led_toggle(RGB_DOWN);
	}

	if (buttons_checkButton(RIGHT) == PUSHED){
		rgb_led_toggle(RGB_RIGHT);
	}

	if ((buttons_checkButton(LEFT) == PUSHED)){
		rgb_led_toggle(RGB_LEFT);
	}
}

void joystick_task_execute(void) {
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {

}


