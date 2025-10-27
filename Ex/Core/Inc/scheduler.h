/*
 * scheduler.h
 *
 *  Created on: Oct 24, 2025
 *      Author: laptopaz
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_
#include "main.h"
#include <stdint.h>
#define SCH_MAX_TASKS	6

typedef struct{
	void (*pTask)(void);
	uint32_t Delay;
	uint32_t Period;
	uint32_t RunMe;
	uint32_t TaskID;
} sTask;


//=========ERROR DEFINE===========
#define ERROR_SCH_SYSTEM_NORMAL								0
#define ERROR_SCH_TOO_MANY_TASKS							1
#define ERROR_SCH_WAITING_FOR_SLAVE_TO_ACK					2
#define	ERROR_SCH_WAITING_FOR_START_COMMAND_FROM_MASTER		3
#define ERROR_SCH_ONE_OR_MORE_SLAVES_DID_NOT_START			4
#define ERROR_SCH_LOST_SLAVE								5
#define ERROR_SCH_CAN_BUS_ERROR								6
#define ERROR_I2C_WRITE_BYTE_AT24C64						7
#define ERROR_SCH_INVALID_INDEX								8

//=========FUNCTION SCHEDULER==========
void SCH_Init(void);
void SCH_Update(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Delete_Task(uint32_t taskID);


#endif /* INC_SCHEDULER_H_ */
