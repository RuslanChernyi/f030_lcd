/*
 * i2c_manager.c
 *
 *  Created on: 17 бер. 2026 р.
 *      Author: UGK
 */
#include <i2c_driver.h>
#include "main.h"
#include "i2c_manager.h"
#include "i2c_queue.h"
#include "timeout.h"

s_i2c_manager_t i2c_mgr;
en_i2c_events_t i2c_event;

static void init(s_i2c_manager_t * manager);
static void idle(s_i2c_manager_t * manager);
static void start(s_i2c_manager_t * manager);
static int32_t transmit(s_i2c_manager_t * manager);
static int32_t receive(s_i2c_manager_t * manager);
static void get_next_from_queue(s_i2c_manager_t * manager);
static void transaction_complete(s_i2c_manager_t * manager);
static int32_t transaction_error(s_i2c_manager_t * manager);

void i2c_manager(s_i2c_manager_t * manager)
{
	switch (manager->state) {

		case I2C_STATE_INIT:
			init(manager);
			break;
		case I2C_STATE_IDLE:
			idle(manager);
			break;
		case I2C_STATE_START:
			start(manager);
			break;
		case I2C_STATE_TX_DMA:
			transmit(manager);
			break;
		case I2C_STATE_RX_DMA:
			receive(manager);
			break;
		case I2C_STATE_PROCESSING:
			transaction_complete(manager);
			break;
		case I2C_STATE_ERROR:
			transaction_error(manager);
			break;
		default:
			break;
	}
}

static void init(s_i2c_manager_t * manager)
{
	manager->state = I2C_STATE_INIT;
	manager->retries = I2C_TRANSACTION_RETRIES;
	manager->retries_count = 0;
	manager->current_transaction = NULL;
	manager->current_time = get_systick_ms();
	manager->state = I2C_STATE_IDLE;
	manager->i2c_driver = i2c_dma_init(I2C1, DMA1_Channel2, DMA1_Channel3, DMA1);
}
static void idle(s_i2c_manager_t * manager)
{
	if(!queue_is_empty(&manager->queue))
	{
		get_next_from_queue(manager);
	}
	manager->state = I2C_STATE_START;
	return;
}
static void start(s_i2c_manager_t * manager)
{
	if(manager->current_transaction != NULL)
	{
		if(manager->current_transaction->direction == RECEIVE)
			manager->state = I2C_STATE_RX_DMA;
		else
			manager->state = I2C_STATE_TX_DMA;
	}
	else
	{
		manager->state = I2C_STATE_ERROR;
	}
}
static int32_t transmit(s_i2c_manager_t * manager)
{

	uint32_t error = i2c_driver_transmit(&manager->i2c_driver,
			manager->current_transaction->address,
			manager->current_transaction->tx_buffer,
			manager->current_transaction->tx_len);
	if (error != 0)
	{
		manager->state = I2C_STATE_ERROR;
		return error;
	}
	return QUEUE_NO_ERROR;
}
static int32_t receive(s_i2c_manager_t * manager)
{
	uint32_t error = i2c_driver_receive(&manager->i2c_driver,
			manager->current_transaction->address,
			manager->current_transaction->rx_buffer,
			manager->current_transaction->rx_len);
	if (error != 0)
	{
		manager->state = I2C_STATE_ERROR;
		return error;
	}
	return QUEUE_NO_ERROR;
}
static void transaction_complete(s_i2c_manager_t * manager)
{
	if (manager->current_transaction->callback)
		manager->current_transaction->callback(manager->current_transaction, manager->current_transaction->status);
	queue_pop(&manager->queue);
	manager->current_transaction = NULL;
	manager->retries_count = 0;
	manager->state = I2C_STATE_IDLE;
	return;
}
static void get_next_from_queue(s_i2c_manager_t * manager)
{
	if (manager->state == I2C_STATE_IDLE)
	{
		manager->current_transaction = queue_peek(&manager->queue);
		if(manager->current_transaction)
		{
			manager->current_time = get_systick_ms();
			manager->state = I2C_STATE_START;
		}
	}
	return;
}
static int32_t transaction_error(s_i2c_manager_t * manager)
{
	if (manager->retries_count < manager->retries)
	{
		manager->retries_count++;
		manager->current_transaction->status = TRANSACTION_ERROR;
		manager->state = I2C_STATE_START;
	}
	else
	{
		manager->retries_count = 0;
		return TRANSACTION_ERROR;
	}
	return QUEUE_NO_ERROR;
}

int32_t i2c_tx_async(s_i2c_manager_t * manager, uint16_t address, uint8_t * buffer, uint32_t len)
{
	if ( (address >= 1023) && (len >= 0xFF) )
	{
		return -1;
	}
	s_i2c_transaction_t request;
	request.address = address;
	request.direction = TRANSMIT;
	request.tx_buffer = buffer;
	request.tx_len = len;
	request.status = TRANSACTION_REQUEST;
	queue_push(&manager->queue, &request);
	return 0;
}
int32_t i2c_tx_blocking(s_i2c_manager_t * manager, uint16_t address, uint8_t * buffer, uint32_t len)
{
	if ( (address >= 1023) && (len >= 0xFF) )
	{
		return -1;
	}
	s_i2c_transaction_t request;
	request.address = address;
	request.direction = TRANSMIT;
	request.tx_buffer = buffer;
	request.tx_len = len;
	request.status = TRANSACTION_REQUEST;
	queue_push_blocking(&request, manager);
	return 0;
}
int32_t i2c_rx_async(s_i2c_manager_t * manager, uint16_t address, uint8_t * buffer, uint32_t len)
{
	if ( (address >= 1023) && (len >= 0xFF) )
	{
		return -1;
	}
	s_i2c_transaction_t request;
	request.address = address;
	request.direction = RECEIVE;
	request.tx_buffer = buffer;
	request.tx_len = len;
	request.status = TRANSACTION_REQUEST;
	queue_push(&manager->queue, &request);
	return 0;
}
int32_t i2c_rx_blocking(s_i2c_manager_t * manager, uint16_t address, uint8_t * buffer, uint32_t len)
{
	if ( (address >= 1023) && (len >= 0xFF) )
	{
		return -1;
	}
	s_i2c_transaction_t request;
	request.address = address;
	request.direction = RECEIVE;
	request.tx_buffer = buffer;
	request.tx_len = len;
	request.status = TRANSACTION_REQUEST;
	queue_push_blocking(&request, manager);
	return 0;
}

void i2c_manager_interrupt_callback(void)
{
	i2c_driver_it_handler(&(i2c_mgr.i2c_driver));
	if(i2c_mgr.i2c_driver.driver_state != 0)
	{
		i2c_mgr.state = I2C_STATE_ERROR;
	}
	else
	{
		i2c_mgr.state = I2C_STATE_PROCESSING;
	}
}
