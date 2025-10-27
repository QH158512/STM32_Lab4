/*
 * tasks.h
 *
 *  Created on: Oct 24, 2025
 *      Author: laptopaz
 */

#ifndef INC_TASKS_H_
#define INC_TASKS_H_
#include "main.h"

#define NORMAL_STATE		GPIO_PIN_SET		//Off
#define	PRESSED_STATE 		GPIO_PIN_RESET		//On
extern volatile int button1_flag;

void clearAllLed(void);

void task1(void);
void task2(void);
void task3(void);
void task4(void);
void task5(void);
void OneShot(void);
void taskBinaryPattern(void);
void getKeyInput(void);


#endif /* INC_TASKS_H_ */
