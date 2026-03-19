/*
 * timeout.c
 *
 *  Created on: 16 бер. 2026 р.
 *      Author: UGK
 */
#include "main.h"
volatile uint32_t system_tick;

void HAL_IncTick(void)
{
	system_tick++;
}

uint32_t get_systick_ms(void)
{
	return system_tick;
}

int32_t timeout_ms(uint32_t start, uint32_t timeout_ms)
{
	return ((get_systick_ms() - start) >= timeout_ms);
}
