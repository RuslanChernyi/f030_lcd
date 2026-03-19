/*
 * i2c_queue.h
 *
 *  Created on: 18 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_I2C_QUEUE_H_
#define INC_I2C_QUEUE_H_
#include "i2c_manager.h"
int32_t queue_pop(s_i2c_queue_t * queue);
int32_t queue_push(s_i2c_queue_t * queue, s_i2c_transaction_t * transaction);
int32_t queue_push_blocking(s_i2c_transaction_t * t, s_i2c_manager_t * i2c_mgr);
s_i2c_transaction_t * queue_peek(s_i2c_queue_t * queue);
uint8_t queue_is_empty(s_i2c_queue_t * queue);
void queue_init(s_i2c_manager_t * i2c_mgr);
#endif /* INC_I2C_QUEUE_H_ */
