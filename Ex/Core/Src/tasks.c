/*
 * tasks.c
 *
 *  Created on: Oct 24, 2025
 *      Author: laptopaz
 */

#include "tasks.h"

int keyReg0 = NORMAL_STATE;
int keyReg1 = NORMAL_STATE;
int keyReg2 = NORMAL_STATE;
int keyReg3 = NORMAL_STATE;
volatile int button1_flag = 0;


void clearAllLed(void){
	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LED5_GPIO_Port, LED5_Pin, GPIO_PIN_RESET);
}


void task1(void){
	HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
}

void task2(void){
	HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
}

void task3(void){
	HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);
}

void task4(void){
	HAL_GPIO_TogglePin(LED4_GPIO_Port, LED4_Pin);
}

void task5(void){
	HAL_GPIO_TogglePin(LED5_GPIO_Port, LED5_Pin);
}

void OneShot(void){
	HAL_GPIO_TogglePin(ONESHOT_GPIO_Port, ONESHOT_Pin);
}

static void subKeyProcess(void){
	//button1_flag = 1;
	HAL_GPIO_TogglePin(LED_BUTTON_GPIO_Port, LED_BUTTON_Pin);
}

void getKeyInput(void){
	keyReg0 = keyReg1;
	keyReg1 = keyReg2;
	keyReg2 = HAL_GPIO_ReadPin(BUTTON1_GPIO_Port, BUTTON1_Pin);

	if ((keyReg0 == keyReg1) && (keyReg1 == keyReg2)){			//Not bouncing case, stable button
		if (keyReg3 != keyReg2){								//Edge
			keyReg3 = keyReg2;
			if (keyReg2 == PRESSED_STATE){
				//TODO
				subKeyProcess();
				//timerForKeyPress = 200;
			}
		}
	}
}


static uint8_t counter = 0;
void taskBinaryPattern(void){
	counter = counter + 1;
	if (counter == 32){
		counter = 0;
	}

	HAL_GPIO_WritePin(LED5_GPIO_Port, LED5_Pin, (counter & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);		//00001
	HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, (counter & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);		//00010
	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, (counter & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);		//00100
	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, (counter & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);		//01000
	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, (counter & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);		//10000
}



