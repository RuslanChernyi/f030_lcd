/*
 * i2c_manager.c
 *
 *  Created on: 17 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_I2C_MANAGER_C_
#define INC_I2C_MANAGER_C_

#define I2C_TRANSACTION_RETRIES 3

#include <i2c_driver.h>
#include "main.h"

#define I2C_QUEUE_SIZE 4

typedef enum
{
	NO_EVENT,
	I2C_DONE,
	I2C_ERROR,
}en_i2c_events_t;

/* enDir_t */
typedef enum
{
	TRANSMIT,
	RECEIVE
}enDir_t;

/* enI2CQueueError_t */
typedef enum
{
	QUEUE_IS_FULL = -10,
	QUEUE_IS_EMPTY,
	QUEUE_PENDING_TIMEOUT,
	QUEUE_SOMETHING_WENT_WRONG,
	QUEUE_NO_ERROR = 0
}en_i2c_queueError_t;
/* enI2CQueueStatus_t */
typedef enum
{
	QUEUE_STATUS_PENDING,
	QUEUE_STATUS_OK,
	QUEUE_STATUS_ERROR,
}en_i2c_queue_status_t;

/* en_i2c_manager_state_t */
typedef enum
{
	I2C_STATE_INIT,
	I2C_STATE_IDLE,
	I2C_STATE_SEND_REG,
	I2C_STATE_START,
	I2C_STATE_TX_DMA,
	I2C_STATE_RX_DMA,
	I2C_STATE_PROCESSING,
	I2C_STATE_ERROR
}en_i2c_manager_state_t;

/* en_i2c_transaction_status_t */
typedef enum
{
	TRANSACTION_REQUEST,
	TRANSACTION_PROCESSING,
	TRANSACTION_COMPLETE,
	TRANSACTION_ERROR
}en_i2c_transaction_status_t;

/* s_i2c_transaction_t */
typedef struct
{
	uint8_t address;
	uint8_t * tx_buffer;
	uint32_t tx_len;

	uint8_t * rx_buffer;
	uint32_t rx_len;

	uint8_t reg; // Use it if you need to send register address to you slave device
	uint8_t reg_used; // Idicates if reg variable is used

	enDir_t direction;

	uint32_t timeout_ms;

	volatile en_i2c_transaction_status_t status;

	void (*callback) (void * context, en_i2c_transaction_status_t status);
	void * context;
}s_i2c_transaction_t;


/* s_i2c_queue_t */
typedef struct
{
	s_i2c_transaction_t buffer[I2C_QUEUE_SIZE];

	volatile uint8_t head;
	volatile uint8_t tail;
	volatile uint8_t count;
	en_i2c_queue_status_t state;
}s_i2c_queue_t;

typedef struct
{
	s_i2c_queue_t queue;
	s_i2c_transaction_t * current_transaction;
	s_i2c_driver_t i2c_driver;
	uint32_t current_time;
	en_i2c_manager_state_t state;
	uint8_t retries;
	uint8_t retries_count;
} s_i2c_manager_t;

extern s_i2c_manager_t i2c_mgr;
extern en_i2c_events_t i2c_event;
void i2c_manager(s_i2c_manager_t * manager);

#endif /* INC_I2C_MANAGER_C_ */
