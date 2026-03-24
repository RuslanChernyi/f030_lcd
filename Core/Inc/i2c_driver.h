/*
 * i2c.h
 *
 *  Created on: 16 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_I2C_DRIVER_H_
#define INC_I2C_DRIVER_H_

#include "main.h"
/* en_driver_state_t */
typedef enum
{
	I2C_DRIVER_UNINITIALIZED,
	I2C_DRIVER_INITIALIZED,
	I2C_DRIVER_TRANSMIT_IT,
	I2C_DRIVER_TRANSMIT_DMA,
	I2C_DRIVER_RECEIVE_IT,
	I2C_DRIVER_RECEIVE_DMA,
	I2C_DRIVER_ERROR
}en_driver_state_t;
/* Possible driver events */
typedef enum
{
	DRIVER_TRANSFER_COMPLETE,
	DRIVER_I2C_BUS_ERROR,
	DRIVER_DMA_BUS_ERROR,
	DRIVER_MESSAGE_ERROR,
	DRIVER_STARTED_PROCESSING
}en_driver_event_t;
/* s_i2c_driver_t */
typedef struct
{
    I2C_TypeDef *i2c;

    uint8_t dma_used;
    DMA_Channel_TypeDef *tx_dma;
    uint8_t dma_tx_ch_id;
    DMA_Channel_TypeDef *rx_dma;
    uint8_t dma_rx_ch_id;
    DMA_TypeDef * dma;

    uint8_t byte_count;
    volatile uint8_t	* buffer;
    uint32_t buffer_size;
    uint16_t address;

    en_driver_event_t event;
    enDir_t direction;

    volatile en_driver_state_t driver_state;
    volatile int32_t driver_error;
    void(*interrupt_handler)(s_i2c_driver_t * i2c_driver);
} s_i2c_driver_t;



/* Hal wrapper */
int32_t i2c_hal_dmatx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size);
int32_t i2c_hal_dmarx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size);

/* Actual functions */
s_i2c_driver_t i2c_dma_init(I2C_TypeDef * i2cx, DMA_Channel_TypeDef * tx_dma_chan,
		DMA_Channel_TypeDef * rx_dma_chan, DMA_TypeDef * DMA);
int32_t i2c_driver_transmit(s_i2c_driver_t * i2c_driver, uint16_t slave_address, uint8_t * byte, uint32_t size);
int32_t i2c_driver_receive(s_i2c_driver_t * i2c_driver, uint16_t slave_address, uint8_t * byte, uint32_t size);
/* Interrupt handler */
int32_t i2c_driver_it_handler(s_i2c_driver_t * i2c_driver);

/* Event hanlder */
inline uint32_t getEvent(s_i2c_driver_t * driver);


#endif /* INC_I2C_DRIVER_H_ */
