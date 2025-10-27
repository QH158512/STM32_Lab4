/*
 * scheduler.c
 *
 *  Created on: Oct 24, 2025
 *      Author: laptopaz
 */

#include "scheduler.h"

int currentTask = 0;
sTask SCH_TaskList[SCH_MAX_TASKS];
//ERROR Code init at 0 -> SYSTEM IS NORMAL
uint32_t ERROR_CODE_G = 0;

//================SCHEDULER INITIALIZE================
void SCH_Init(void){
	//Delete all tasks
	for (uint32_t i = 0; i < SCH_MAX_TASKS; i++){
		SCH_Delete_Task(i);
	}

}

//================SCHEDULER UPDATE================
//Every ticks (10ms), program will call this SCH_Update one time
void SCH_Update(void){
	for (int i = 0; i < SCH_MAX_TASKS; i++){
		if (SCH_TaskList[i].pTask != NULL) {
			if (SCH_TaskList[i].Delay == 0){
				SCH_TaskList[i].RunMe += 1;
				SCH_TaskList[i].Delay = SCH_TaskList[i].Period;
			} else {							//Delay > 0
				SCH_TaskList[i].Delay -= 1;
			}
		}
	}
}
//================SCHEDULER ADD TASKS================
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD){
	if (currentTask == SCH_MAX_TASKS){
		ERROR_CODE_G = ERROR_SCH_TOO_MANY_TASKS;

		return SCH_MAX_TASKS;
	}

	SCH_TaskList[currentTask].pTask = pFunction;
	SCH_TaskList[currentTask].Delay = DELAY;
	SCH_TaskList[currentTask].Period = PERIOD;
	SCH_TaskList[currentTask].RunMe = 0;
	SCH_TaskList[currentTask].TaskID = currentTask;

	currentTask += 1;
	return currentTask;
}
//================THE DISPATCHER================
//Check timer flag (check RunMe if > 0), if RunMe > 0 -> call Task that pointer point to
void SCH_Dispatch_Tasks(void){
	for (int i = 0; i < SCH_MAX_TASKS; i++){
		if (SCH_TaskList[i].RunMe > 0){
			SCH_TaskList[i].RunMe -= 1;
			(*SCH_TaskList[i].pTask)();

			//	If parameter Period = 0, One shot task
			if (SCH_TaskList[i].Period == 0){
				SCH_Delete_Task(i);
			}
		}
	}
}
//================DELETE TASKS================
uint32_t SCH_Delete_Task(uint32_t taskID){

	//			RETURN ERROR CODE - INVALID INDEX
	if (taskID >= SCH_MAX_TASKS){
		ERROR_CODE_G = ERROR_SCH_INVALID_INDEX;
		return ERROR_CODE_G;
	}

	//			RETURN ERROR CODE - INVALID INDEX
	if (SCH_TaskList[taskID].pTask == NULL){
		ERROR_CODE_G = ERROR_SCH_INVALID_INDEX;
		return ERROR_CODE_G;
	}



	SCH_TaskList[taskID].pTask = NULL;
	SCH_TaskList[taskID].Delay = 0;
	SCH_TaskList[taskID].Period = 0;
	SCH_TaskList[taskID].RunMe = 0;
	SCH_TaskList[taskID].TaskID = 0;
	currentTask -= 1;

	return taskID;
}



