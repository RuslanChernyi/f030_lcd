/*
 * putchar.c
 *
 *  Created on: 9 бер. 2026 р.
 *      Author: UGK
 */

#include "main.h"
#include "printf.h"

extern UART_HandleTypeDef huart1;

void _putchar(char character)
{
	HAL_UART_Transmit_DMA(&huart1,(uint8_t*) &character, 1);
}
