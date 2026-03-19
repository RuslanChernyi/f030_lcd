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
	I2C_DRIVER_TX,
	I2C_DRIVER_RX,
	I2C_DRIVER_ERROR
}en_driver_state_t;
/* sI2C_driver_t */
typedef struct
{
    I2C_TypeDef *i2c;

    DMA_Channel_TypeDef *tx_dma;
    uint8_t dma_tx_ch_id;
    DMA_Channel_TypeDef *rx_dma;
    uint8_t dma_rx_ch_id;
    DMA_TypeDef * dma;

    volatile uint8_t	* buffer;
    uint32_t buffer_size;
    uint16_t address;

    volatile en_driver_state_t driver_state;
    volatile int32_t driver_error;
} s_i2c_driver_t;

s_i2c_driver_t i2c_dma_init(I2C_TypeDef * i2cx, DMA_Channel_TypeDef * tx_dma_chan,
		DMA_Channel_TypeDef * rx_dma_chan, DMA_TypeDef * DMA);

/* Hal wrapper */
int32_t i2c_hal_dmatx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size);
int32_t i2c_hal_dmarx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size);
/* Wrapper for manager */
int32_t i2c_manager_dmatx(uint16_t slaveAddress, uint8_t * byte, uint32_t size);
int32_t i2c_manager_dmarx(uint16_t slaveAddress, uint8_t * byte, uint32_t size);
/* Actual functions */
int32_t i2c_dma_tx(s_i2c_driver_t * i2cx, uint16_t slave_address, uint8_t * byte, uint32_t size);
int32_t i2c_dma_rx(s_i2c_driver_t * i2cx, uint16_t slave_address, uint8_t * byte, uint32_t size);

int32_t i2c_driver_callback(s_i2c_driver_t * i2cx);
void dma_i2c_driver_callback(s_i2c_driver_t * i2cx);

#endif /* INC_I2C_DRIVER_H_ */
