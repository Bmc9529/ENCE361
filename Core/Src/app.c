/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "gpio.h"
#include "app.h"
#include "pacer.h"




void app_main(void){
	pacer_tasks_init();
	while (1){
		pacer_execute();
	}
}

