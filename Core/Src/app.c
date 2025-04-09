/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "tasks.h"
#include "app.h"
#include "steps.h"


void app_main(void){
	step_init();
	tasks_init();
	while (1){
		pacer_execute();
	}
}

