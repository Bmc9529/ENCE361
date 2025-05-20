/*
 * app.c
 *
 *  Created on: Feb 27, 2025
 *      Author: bmc200
 */
#include "app.h" // includes the app header file
#include "tasks.h" // for pacer execute

// run main code
void app_main(void){
	// initialise tasks
	tasks_init();
	while (1){
		// run pacer code
		pacer_execute();
	}
}

