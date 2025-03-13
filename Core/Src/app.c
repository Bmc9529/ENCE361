/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "tasks.h"
#include "gpio.h"
#include "app.h"




void app_main(void){
	tasks_init();
	while (1){
		pacer_execute();
	}
}

