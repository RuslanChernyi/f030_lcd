/*
 * i2c.c
 *
 *  Created on: 16 бер. 2026 р.
 *      Author: UGK
 */
#include <i2c_driver.h>
#include "main.h"
#include "timeout.h"
/*** Defines ***/
#define TIMEOUT 10
/*** Enums and structures ***/
/* enI2C_Error_t */
typedef enum{
	ARBITRATION_LOSS = -60,
	BUS_ERROR,
	NO_ACKNOWLEDGE_RECEIVED,
	DMA_IS_BUSY,
	I2C_IS_BUSY,
	INITIALIZATION_ERROR,
	DMA_ERROR,
}enI2C_Error_t;
//static s_i2c_driver_t i2c;

/*** Function prototypes ***/
static void i2c_start(s_i2c_driver_t * i2cx, uint32_t readFlag);
static int32_t dma_tx_config(DMA_Channel_TypeDef * dma_cx, s_i2c_driver_t * i2cx);
static int32_t dma_rx_config(DMA_Channel_TypeDef * dma_cx, s_i2c_driver_t * i2cx);
static void dma_start(DMA_Channel_TypeDef * dma_cx);



/**** STM_HAL wrappers ****/
int32_t i2c_hal_dmatx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size)
{
	s_i2c_driver_t i2c;
	i2c.i2c = hi2cx->Instance;
	i2c.tx_dma = hi2cx->hdmatx->Instance;
	return i2c_dma_tx(&i2c, slaveAddress, byte, size);
}
int32_t i2c_hal_dmarx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size)
{
	s_i2c_driver_t i2c;
	i2c.i2c = hi2cx->Instance;
	i2c.rx_dma = hi2cx->hdmarx->Instance;
	return i2c_dma_rx(&i2c, slaveAddress, byte, size);
}
///**** Manager wrapper ****/
//int32_t i2c_manager_dmatx(uint16_t slaveAddress, uint8_t * byte, uint32_t size)
//{
//	return i2c_dma_tx(&i2c, slaveAddress, byte, size);
//}
//int32_t i2c_manager_dmarx(uint16_t slaveAddress, uint8_t * byte, uint32_t size)
//{
//	return i2c_dma_rx(&i2c, slaveAddress, byte, size);
//}
/**** CMSIS driver ****/
/* Basic initialization. Saves i2c structs to one global structure used by most functions in this file */
s_i2c_driver_t i2c_dma_init(I2C_TypeDef * i2cx, DMA_Channel_TypeDef * tx_dma_chan,
		DMA_Channel_TypeDef * rx_dma_chan, DMA_TypeDef * DMA)
{
	s_i2c_driver_t i2c_driver;
	i2c_driver.driver_state = I2C_DRIVER_UNINITIALIZED;
	if ( (i2cx == NULL) || (tx_dma_chan == NULL) || (rx_dma_chan == NULL) || (DMA == NULL))
	{
		i2c_driver.driver_state = I2C_DRIVER_ERROR;
		i2c_driver.driver_error = INITIALIZATION_ERROR;
		return i2c_driver;
	}
	i2c_driver.i2c = i2cx;
	i2c_driver.rx_dma = rx_dma_chan;
	i2c_driver.tx_dma = tx_dma_chan;
	i2c_driver.dma = DMA;
	i2c_driver.driver_state = I2C_DRIVER_INITIALIZED;
	return i2c_driver;
}
/* Send a "size" amount of bytes to a slave with i2c interface using dma channel
 * Possible errors:
 * I2C_IS_BUSY_TIMEOUT
 * DMA_BUSY_TIMEOUT
 * */
int32_t i2c_dma_tx(s_i2c_driver_t * i2cx, uint16_t slave_address, uint8_t * byte, uint32_t size)
{
	i2cx->address = slave_address;
	i2cx->buffer = byte;
	i2cx->buffer_size = size;
	i2cx->driver_error = 0;
	i2cx->driver_state = I2C_DRIVER_TX;

	/* Check if i2cx is busy */
	if(i2cx->i2c->ISR & I2C_ISR_BUSY)
	{
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = I2C_IS_BUSY;
		return I2C_IS_BUSY;
	}
	/* Configure dma */
	if( (dma_tx_config(i2cx->tx_dma, i2cx)) != OK)
	{
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = DMA_IS_BUSY;
		return DMA_IS_BUSY;
	}
	/* Enable i2c transmit for dma accsess */
	i2cx->i2c->CR1 |= I2C_CR1_TXDMAEN;
	/* Configure i2c message */
	i2c_start(i2cx, 0);
	/* Start transfer */
	dma_start(i2cx->tx_dma);
	/* Next it will go to dma interrupt and after that to i2c interrupt
	 * I2C part will be handled in i2c interrupt
	 */
	return OK;
}
/* Receive a "size" amount of bytes from a slave with i2c interface using dma channel
 * Possible errors:
 * I2C_IS_BUSY_TIMEOUT
 * DMA_BUSY_TIMEOUT
 * */
int32_t i2c_dma_rx(s_i2c_driver_t * i2cx, uint16_t slave_address, uint8_t * byte, uint32_t size)
{
	i2cx->address = slave_address;
	i2cx->buffer = byte;
	i2cx->buffer_size = size;
	i2cx->driver_error = 0;
	i2cx->driver_state = I2C_DRIVER_RX;

	/* Check if i2cx is busy */
	if(i2cx->i2c->ISR & I2C_ISR_BUSY)
	{
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = I2C_IS_BUSY;
		return I2C_IS_BUSY;
	}
	/* Configure dma */
	if( (dma_rx_config(i2cx->rx_dma, i2cx)) != OK)
	{
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = DMA_IS_BUSY;
		return DMA_IS_BUSY;
	}
	/* Enable i2c receive for dma accsess */
	i2cx->i2c->CR1 |= I2C_CR1_RXDMAEN;
	/* Configure i2c message */
	i2c_start(i2cx, 1);
	/* Start transfer */
	dma_start(i2cx->rx_dma);
	/* Next it will go to dma interrupt and after that to i2c interrupt
	 * I2C part will be handled in i2c interrupt
	 */
	return OK;
}
/*
 * Initialize i2c message
 * InputParam:
 * slave_address - i2c slave address,
 * size - amount of bytes to transmit/receive
 * readFlag - 1 - for read, 0 - for write operation
 */
static void i2c_start(s_i2c_driver_t * i2cx, uint32_t readFlag)
{
	uint32_t i2c_cr2_configuration = (i2cx->buffer_size << I2C_CR2_NBYTES_Pos)
									| ((uint8_t)i2cx->address << (I2C_CR2_SADD_Pos))
									| I2C_CR2_AUTOEND
									| (readFlag << I2C_CR2_RD_WRN_Pos);

	i2cx->i2c->CR2 = i2c_cr2_configuration;
	i2cx->i2c->CR2 |= I2C_CR2_START;

}
/* DMA configure */
/* Possible errors: DMA_BUSY_TIMEOUT */
static int32_t dma_tx_config(DMA_Channel_TypeDef * dma_cx, s_i2c_driver_t * i2cx)
{
	/* Wait while dma is busy */
	if((dma_cx->CCR & DMA_CCR_EN))
	{
		return DMA_IS_BUSY;
	}
	/* Reset previous configuration */
	dma_cx->CCR = 0;
	/* Enable clock, just in case */
	RCC->AHBENR |= RCC_AHBENR_DMAEN;
	/* Set source and destination */
	dma_cx->CPAR = (uint32_t)&i2cx->i2c->TXDR; 	// Peripheral destination
	dma_cx->CCR |= (BYTE<<DMA_CCR_PSIZE_Pos);	// Peripheral data size

	dma_cx->CMAR = (uint32_t)i2cx->buffer;		// Memory source
	dma_cx->CCR |= (BYTE<<DMA_CCR_MSIZE_Pos);// Memory data size
	/* Set amount of data elements to transfer */
	dma_cx->CNDTR = i2cx->buffer_size;
	/* Configure channel */
	dma_cx->CCR |= DMA_CCR_MINC // Enable memory pointer increment
				| DMA_CCR_DIR 	// Enable memory to peripheral direction
				| DMA_CCR_TCIE;	// Enable transfer complete interrupt

	/* DMA is configured. Now to configure i2c and enable DMA to start transfer */
	return OK;
}
static int32_t dma_rx_config(DMA_Channel_TypeDef * dma_cx, s_i2c_driver_t * i2cx)
{
	/* Wait while dma is busy */
	if((dma_cx->CCR & DMA_CCR_EN))
	{
		return DMA_IS_BUSY;
	}
	/* Reset previous configuration */
	dma_cx->CCR = 0;
	/* Enable clock, just in case */
	RCC->AHBENR |= RCC_AHBENR_DMAEN;
	/* Set source and destination */
	dma_cx->CPAR = (uint32_t)&i2cx->i2c->RXDR; 	// Peripheral destination
	dma_cx->CCR |= (BYTE<<DMA_CCR_PSIZE_Pos);	// Peripheral data size

	dma_cx->CMAR = (uint32_t)i2cx->buffer;		// Memory source
	dma_cx->CCR |= (BYTE<<DMA_CCR_MSIZE_Pos);// Memory data size
	/* Set amount of data elements to transfer */
	dma_cx->CNDTR = i2cx->buffer_size;
	/* Configure channel */
	dma_cx->CCR &= ~(DMA_CCR_DIR); 	// Enable peripheral to memory direction
	dma_cx->CCR |= DMA_CCR_MINC // Enable memory pointer increment
				| DMA_CCR_TCIE;	// Enable transfer complete interrupt
	/* DMA is configured. Now to configure i2c and enable DMA to start transfer */
	return OK;
}
static void dma_start(DMA_Channel_TypeDef * dma_cx)
{
	dma_cx->CCR |= DMA_CCR_EN;	// Start transfer
	/* Next it will be handeled in dmax_interrupt */
	return;
}
/* Put this function in i2c interrupt handle */
int32_t i2c_driver_callback(s_i2c_driver_t* i2cx)
{
	/* Check for errors on i2c bus */
	if ( (i2cx->i2c->ISR & I2C_ISR_ARLO) != 0)
	{
		i2cx->i2c->ICR |= I2C_ICR_ARLOCF;
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = ARBITRATION_LOSS;
		return ARBITRATION_LOSS;
	}
	if ( (i2cx->i2c->ISR & I2C_ISR_BERR) != 0)
	{
		i2cx->i2c->ICR |= I2C_ICR_BERRCF;
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = BUS_ERROR;
		return BUS_ERROR;
	}
	if ( (i2cx->i2c->ISR & I2C_ISR_NACKF) != 0)
	{
		i2cx->i2c->ICR |= I2C_ICR_NACKCF;
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = NO_ACKNOWLEDGE_RECEIVED;
		return NO_ACKNOWLEDGE_RECEIVED;
	}

	/* Clear the stop flag */
	if ( (i2cx->i2c->ISR & I2C_ISR_STOPF) != 0)
	{
		i2cx->i2c->ICR |= I2C_ICR_STOPCF;
	}
	i2cx->driver_state = I2C_DRIVER_INITIALIZED;
	return OK;
}
/* Put this function in dma interrupt handle */
void dma_i2c_driver_callback(s_i2c_driver_t * i2cx)
{
	/* TRANSMIT */
	/* Check if channel 2 (i2c_transmit) transfer is complete */
	if(i2cx->dma->ISR & DMA_ISR_TCIF2)
	{
		i2cx->dma->IFCR |= DMA_IFCR_CTCIF2; // Clear flag
		i2cx->tx_dma->CCR = 0;	// Disable dma channel for stm32f030 i2c_transmit
	}
	/* Check for dma_channel 2 errors */
	if(i2cx->dma->ISR & DMA_ISR_TEIF2)
	{
		/* Error */
		i2cx->dma->IFCR |= DMA_IFCR_CTEIF2; // Clear error flag
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = DMA_ERROR;

	}

	/* RECEIVE */
	/* Check if channel 3 (i2c_receive) transfer is complete */
	if(i2cx->dma->ISR & DMA_ISR_TCIF3)
	{
		i2cx->dma->IFCR |= DMA_IFCR_CTCIF3; // Clear flag
		i2cx->rx_dma->CCR = 0;	// Disable dma channel for stm32f030 i2c_receive
	}
	/* Check for dma_channel 2 errors */
	if(i2cx->dma->ISR & DMA_ISR_TEIF3)
	{
		/* Error */
		i2cx->dma->IFCR |= DMA_IFCR_CTEIF3; // Clear error flag
		i2cx->driver_state = I2C_DRIVER_ERROR;
		i2cx->driver_error = DMA_ERROR;
	}
	return;
}
