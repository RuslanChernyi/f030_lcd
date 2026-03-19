/*
 * queues.c
 *
 *  Created on: 16 бер. 2026 р.
 *      Author: UGK
 */
#include "i2c_queue.h"
#include "i2c_manager.h"
#include "main.h"
#include "timeout.h"
#include "string.h"

static inline uint8_t queue_is_full(s_i2c_queue_t * queue);

s_i2c_queue_t i2c_queue;


void queue_init(s_i2c_manager_t * i2c_mgr)
{
	memset(i2c_mgr->queue.buffer, 0, (I2C_QUEUE_SIZE * sizeof(s_i2c_transaction_t)));
	i2c_mgr->queue.count = 0;
	i2c_mgr->queue.head = 0;
	i2c_mgr->queue.tail = 0;
	i2c_mgr->queue.state = QUEUE_STATUS_OK;
	return;
}
/* Send message to queue.
 * This is an async function for heavy load usage (drivers).
 * It is a wrapper for i2c_queue_push */

/* Send message to queue and wait till it is sent.
 * Used for simple transactions.
 * It is a wrapper for i2c_queue_push */
int32_t queue_push_blocking(s_i2c_transaction_t * t, s_i2c_manager_t * i2c_mgr)
{
	uint8_t err = queue_push(&i2c_mgr->queue, t);
	if(err != 0)
		return err;
	uint32_t timeout_start = get_systick_ms();
	while(t->status == TRANSACTION_PROCESSING)
	{
		if(timeout_ms(timeout_start, 5))
			return QUEUE_PENDING_TIMEOUT;
	}
	return (t->status == TRANSACTION_COMPLETE) ? QUEUE_NO_ERROR : QUEUE_SOMETHING_WENT_WRONG;
}
/* Push i2c message payload to queue. */
int32_t queue_push(s_i2c_queue_t * queue, s_i2c_transaction_t * transaction)
{
	if(queue_is_full(queue))
		return QUEUE_IS_FULL;
	queue->buffer[queue->head] = *transaction;
	queue->head = (queue->head+1)%I2C_QUEUE_SIZE;
	queue->count++;
	return QUEUE_NO_ERROR;
}
/* Pop i2c message payload from queue. Works with *_peek function in tandem*/
int32_t queue_pop(s_i2c_queue_t * queue)
{
	if(queue_is_empty(queue))
		return QUEUE_IS_EMPTY;
	queue->tail = (queue->tail+1)%I2C_QUEUE_SIZE;
	queue->count--;
	return QUEUE_NO_ERROR;
}
s_i2c_transaction_t * queue_peek(s_i2c_queue_t * queue)
{
	if(queue_is_empty(queue))
			return NULL;
	return &queue->buffer[queue->tail];
}
static inline uint8_t queue_is_full(s_i2c_queue_t * queue)
{
	return queue->count == I2C_QUEUE_SIZE;
}
inline uint8_t queue_is_empty(s_i2c_queue_t * queue)
{
	return queue->count == 0;
}
