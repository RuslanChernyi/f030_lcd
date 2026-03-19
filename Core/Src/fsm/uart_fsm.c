/*
 * uart_fsm.c
 *
 *  Created on: 9 бер. 2026 р.
 *      Author: UGK
 */
#include "fsm.h"
#include "uart_fsm.h"



void uart_state_machine (uart_state_t state)
{
	switch(state)
	{
	case UART_IDLE:

		break;
	case UART_START_SENDING:

		break;
	case UART_WAIT_WHILE_SENDING:

		break;
	case UART_SENDING_COMPLETE:

		break;
	case UART_START_RECEIVING:

		break;
	case UART_WAIT_WHILE_RECEIVING:

		break;
	case UART_RECEIVING_COMPLETE:

		break;
	case UART_ERROR:

		break;
	default:
		break;
	}
}
