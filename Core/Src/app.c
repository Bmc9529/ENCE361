/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "app.h" // includes the app header file
#include "tasks.h" // for pacer execute

void app_main(void){
	// initialise tasks and run main loop
	tasks_init();
	while (1){
		pacer_execute();
	}
}

