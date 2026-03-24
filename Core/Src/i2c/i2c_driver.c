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
static s_i2c_driver_t i2c;
uint32_t i2c_driver_event = UNINITIALIZED;
/*** Function prototypes ***/
static void config_it(s_i2c_driver_t * i2c_driver);
static int32_t config_dma(DMA_Channel_TypeDef * dma_cx, s_i2c_driver_t * i2c_driver);
static void start(s_i2c_driver_t * i2c_driver);
static void dma_it_handler(s_i2c_driver_t * i2c_driver);
static inline void setEvent(uint32_t Event_id, s_i2c_driver_t * driver);


/**** STM_HAL wrappers ****/
int32_t i2c_hal_dmatx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size)
{
	i2c.i2c = hi2cx->Instance;
	i2c.tx_dma = hi2cx->hdmatx->Instance;
	return i2c_driver_transmit(&i2c, slaveAddress, byte, size);
}
int32_t i2c_hal_dmarx(I2C_HandleTypeDef * hi2cx, uint16_t slaveAddress, uint8_t * byte, uint32_t size)
{
	i2c.i2c = hi2cx->Instance;
	i2c.rx_dma = hi2cx->hdmarx->Instance;
	return i2c_driver_receive(&i2c, slaveAddress, byte, size);
}

/**** CMSIS driver ****/
/* Basic initialization. Saves i2c structs to one global structure used by most functions in this file */
s_i2c_driver_t i2c_dma_init(I2C_TypeDef * i2cx, DMA_Channel_TypeDef * tx_dma_chan,
		DMA_Channel_TypeDef * rx_dma_chan, DMA_TypeDef * DMA)
{
	s_i2c_driver_t i2c_driver;

	if ( (i2cx == NULL) || (tx_dma_chan == NULL) || (rx_dma_chan == NULL) || (DMA == NULL))
	{
		i2c_driver.driver_error = INITIALIZATION_ERROR;
		return i2c_driver;
	}
	i2c_driver.i2c = i2cx;
	i2c_driver.rx_dma = rx_dma_chan;
	i2c_driver.tx_dma = tx_dma_chan;
	i2c_driver.dma = DMA;
	i2c_driver.byte_count = 0;
	i2c_driver.dma_used = 0;
	return i2c_driver;
}
/* Send a "size" amount of bytes to a slave with i2c interface using dma channel
 * Possible errors:
 * I2C_IS_BUSY_TIMEOUT
 * DMA_BUSY_TIMEOUT
 * */
int32_t i2c_driver_transmit(s_i2c_driver_t * i2c_driver, uint16_t slave_address, uint8_t * byte, uint32_t size)
{
	i2c_driver->address = slave_address;
	i2c_driver->buffer = byte;
	i2c_driver->buffer_size = size;
	i2c_driver->driver_error = 0;
	i2c_driver->direction = TRANSMIT;
	setEvent(DRIVER_STARTED_PROCESSING, i2c_driver);
	/* Check if i2cx is busy */
	if(i2c_driver->i2c->ISR & I2C_ISR_BUSY)
	{
		setEvent(DRIVER_MESSAGE_ERROR, i2c_driver);
		i2c_driver->driver_error = I2C_IS_BUSY;
		return I2C_IS_BUSY;
	}

	if(i2c_driver->dma_used == 1)
	{
		i2c_driver->driver_state = I2C_DRIVER_TRANSMIT_DMA;
		/* Configure dma */
		if( (config_dma(i2c_driver->tx_dma, i2c_driver)) != OK)
		{
			setEvent(DRIVER_MESSAGE_ERROR, i2c_driver);
			i2c_driver->driver_error = DMA_IS_BUSY;
			return DMA_IS_BUSY;
		}
	}
	else
	{
		i2c_driver->driver_state = I2C_DRIVER_TRANSMIT_IT;
		config_it(i2c_driver);
	}
	/* Configure i2c message and start transfer */
	start(i2c_driver);
	/* Next it will go toi2c interrupt */
	return OK;
}
/* Receive a "size" amount of bytes from a slave with i2c interface using dma channel
 * Possible errors:
 * I2C_IS_BUSY_TIMEOUT
 * DMA_BUSY_TIMEOUT
 * */
int32_t i2c_driver_receive(s_i2c_driver_t * i2c_driver, uint16_t slave_address, uint8_t * byte, uint32_t size)
{
	i2c_driver->address = slave_address;
	i2c_driver->buffer = byte;
	i2c_driver->buffer_size = size;
	i2c_driver->driver_error = 0;
	i2c_driver->direction = RECEIVE;
	setEvent(DRIVER_STARTED_PROCESSING, i2c_driver);
	/* Check if i2cx is busy */
	if(i2c_driver->i2c->ISR & I2C_ISR_BUSY)
	{
		setEvent(DRIVER_MESSAGE_ERROR, i2c_driver);
		i2c_driver->driver_error = I2C_IS_BUSY;
		return I2C_IS_BUSY;
	}

	if(i2c_driver->dma_used == 1)
	{
		i2c_driver->driver_state = I2C_DRIVER_RECEIVE_DMA;
		/* Configure dma */
		if( (config_dma(i2c_driver->rx_dma, i2c_driver)) != OK)
		{
			setEvent(DRIVER_MESSAGE_ERROR, i2c_driver);
			i2c_driver->driver_error = DMA_IS_BUSY;
			return DMA_IS_BUSY;
		}
	}
	else
	{
		i2c_driver->driver_state = I2C_DRIVER_RECEIVE_IT;
		config_it(i2c_driver);
	}
	/* Configure i2c message and start transfer */
	start(i2c_driver);
	/* Next it will go toi2c interrupt */
	return OK;
}

/* Theese 3 functions are part of the general receive/transmit functions.
 * Thay configure I2C message and DMA if used.
 * Config_it configures I2C bus to work just with interrupts.
 *
 */
static void config_it(s_i2c_driver_t * i2c_driver)
{
	i2c_driver->i2c->CR1 |= I2C_CR1_TCIE; // Set transfer complete interrupt
	if(i2c_driver->direction == TRANSMIT)
	{
		i2c_driver->i2c->CR2 |= I2C_CR1_TXIE;	// Enable transmit interrupt
	}
	else if(i2c_driver->direction == RECEIVE)
	{
		i2c_driver->i2c->CR2 |= I2C_CR1_RXIE;	// Enable receive interrupt
	}
	i2c_driver->interrupt_handler = &i2c_driver_it_handler;
}
static int32_t config_dma(DMA_Channel_TypeDef * dma_cx, s_i2c_driver_t * i2c_driver)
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

	if(i2c_driver->direction == TRANSMIT)
	{
		/* Source: Memory
		 * Destination: Periphery */
		dma_cx->CPAR = (uint32_t)&i2c_driver->i2c->TXDR; 	// Peripheral destination
		dma_cx->CCR |= (BYTE<<DMA_CCR_PSIZE_Pos);			// Peripheral data size
		dma_cx->CMAR = (uint32_t)i2c_driver->buffer;		// Memory source
		dma_cx->CCR |= (BYTE<<DMA_CCR_MSIZE_Pos);			// Memory data size
		dma_cx->CCR |= DMA_CCR_DIR;							// Enable memory to periphery direction
		i2c_driver->i2c->CR1 |= I2C_CR1_TXDMAEN;			// Enable i2c transmit for dma accsess

	}
	else if(i2c_driver->direction == RECEIVE)
	{
		/* Source: Periphery
		 * Destination: Memory */
		dma_cx->CPAR = (uint32_t)&i2c_driver->i2c->RXDR; 	// Peripheral destination
		dma_cx->CCR |= (BYTE<<DMA_CCR_PSIZE_Pos);			// Peripheral data size
		dma_cx->CMAR = (uint32_t)i2c_driver->buffer;		// Memory source
		dma_cx->CCR |= (BYTE<<DMA_CCR_MSIZE_Pos);			// Memory data size
		dma_cx->CCR &= ~(DMA_CCR_DIR); 						// Enable periphery to memory direction
		i2c_driver->i2c->CR1 |= I2C_CR1_RXDMAEN;			// Enable i2c receive for dma accsess
	}


	/* Set amount of data elements to transfer */
	dma_cx->CNDTR = i2c_driver->buffer_size;
	/* Configure channel */
	dma_cx->CCR |= DMA_CCR_MINC // Enable memory pointer increment
				| DMA_CCR_TCIE;	// Enable transfer complete interrupt
	i2c_driver->interrupt_handler = &i2c_driver_it_handler;
	/* DMA is configured. Now to configure i2c and enable DMA to start transfer */
	return OK;
}
static void start(s_i2c_driver_t * i2c_driver)
{

	uint32_t i2c_cr2_configuration = (i2c_driver->buffer_size << I2C_CR2_NBYTES_Pos)
										| ((uint8_t)i2c_driver->address << (I2C_CR2_SADD_Pos))
										| I2C_CR2_AUTOEND
										| (i2c_driver->direction << I2C_CR2_RD_WRN_Pos);
	i2c_driver->i2c->CR2 = i2c_cr2_configuration;
	i2c_driver->i2c->CR2 |= I2C_CR2_START;
	if(i2c_driver->dma_used == 1)
	{
		// Start transfer
		if(i2c_driver->direction == TRANSMIT)
		{
			i2c_driver->tx_dma->CCR |= DMA_CCR_EN;
		}
		else if(i2c_driver->direction == RECEIVE)
		{
			i2c_driver->rx_dma->CCR |= DMA_CCR_EN;
		}
	}
	/* Next it will be handeled in interrupt_handler function */
}

/* This function should be processed in i2c interrupt */
int32_t i2c_driver_it_handler(s_i2c_driver_t * i2c_driver)
{
//	setEvent(DRIVER_INTERRUPT_PROCESSING, &i2c_driver_event);
	if(i2c_driver->dma_used == 1)
	{
		dma_it_handler(i2c_driver);
	}
	/* Check for errors on i2c bus */
	if ( (i2c_driver->i2c->ISR & I2C_ISR_ARLO) != 0)
	{
		i2c_driver->i2c->ICR |= I2C_ICR_ARLOCF;
		setEvent(DRIVER_I2C_BUS_ERROR, i2c_driver);
		i2c_driver->driver_error = ARBITRATION_LOSS;
		return ARBITRATION_LOSS;
	}
	if ( (i2c_driver->i2c->ISR & I2C_ISR_BERR) != 0)
	{
		i2c_driver->i2c->ICR |= I2C_ICR_BERRCF;
		setEvent(DRIVER_I2C_BUS_ERROR, i2c_driver);
		i2c_driver->driver_error = BUS_ERROR;
		return BUS_ERROR;
	}
	if ( (i2c_driver->i2c->ISR & I2C_ISR_NACKF) != 0)
	{
		i2c_driver->i2c->ICR |= I2C_ICR_NACKCF;
		setEvent(DRIVER_I2C_BUS_ERROR, i2c_driver);
		i2c_driver->driver_error = NO_ACKNOWLEDGE_RECEIVED;
		return NO_ACKNOWLEDGE_RECEIVED;
	}

	/* Clear the stop flag */
	if ( (i2c_driver->i2c->ISR & I2C_ISR_STOPF) != 0)
	{
		i2c_driver->i2c->ICR |= I2C_ICR_STOPCF;
	}
	if(i2c_driver->dma_used == 1)
	{
		setEvent(DRIVER_TRANSFER_COMPLETE, i2c_driver);
		i2c_driver->driver_state = I2C_DRIVER_INITIALIZED;
	}
	else
	{
		if(i2c_driver->direction == RECEIVE)
		{
			if (i2c_driver->i2c->ISR & I2C_ISR_RXNE)
			{
				/* Load next received byte into the next buffer byte */
				i2c_driver->buffer[i2c_driver->byte_count] = i2c_driver->i2c->RXDR;
				i2c_driver->byte_count++;
				if(i2c_driver->byte_count >= i2c_driver->buffer_size)
				{
					i2c_driver->byte_count = 0;
					setEvent(DRIVER_TRANSFER_COMPLETE, i2c_driver);
				}
			}
		}
		else if(i2c_driver->direction == TRANSMIT)
		{
			if (i2c_driver->i2c->ISR & I2C_ISR_TXIS)
			{
				/* Load next buffer byte into the transmit register */
				i2c_driver->i2c->TXDR = i2c_driver->buffer[i2c_driver->byte_count];
				i2c_driver->byte_count++;
				if(i2c_driver->byte_count >= i2c_driver->buffer_size)
				{
					i2c_driver->byte_count = 0;
					setEvent(DRIVER_TRANSFER_COMPLETE, i2c_driver);
				}
			}
		}
	}
	return OK;
}

/* DMA interrupt handler is part of the I2C interrupt handler */
static void dma_it_handler(s_i2c_driver_t * i2c_driver)
{
	/* TRANSMIT */
	/* Check if channel 2 (i2c_transmit) transfer is complete */
	if(i2c_driver->dma->ISR & DMA_ISR_TCIF2)
	{
		i2c_driver->dma->IFCR |= DMA_IFCR_CTCIF2; // Clear flag
		i2c_driver->tx_dma->CCR = 0;	// Disable dma channel for stm32f030 i2c_transmit
	}
	/* Check for dma_channel 2 errors */
	if(i2c_driver->dma->ISR & DMA_ISR_TEIF2)
	{
		/* Error */
		i2c_driver->dma->IFCR |= DMA_IFCR_CTEIF2; // Clear error flag
		setEvent(DRIVER_DMA_BUS_ERROR, i2c_driver);
		i2c_driver->driver_error = DMA_ERROR;

	}

	/* RECEIVE */
	/* Check if channel 3 (i2c_receive) transfer is complete */
	if(i2c_driver->dma->ISR & DMA_ISR_TCIF3)
	{
		i2c_driver->dma->IFCR |= DMA_IFCR_CTCIF3; // Clear flag
		i2c_driver->rx_dma->CCR = 0;	// Disable dma channel for stm32f030 i2c_receive
	}
	/* Check for dma_channel 2 errors */
	if(i2c_driver->dma->ISR & DMA_ISR_TEIF3)
	{
		/* Error */
		i2c_driver->dma->IFCR |= DMA_IFCR_CTEIF3; // Clear error flag
		setEvent(DRIVER_DMA_BUS_ERROR, i2c_driver);
		i2c_driver->driver_error = DMA_ERROR;
	}
	return;
}
inline void setEvent(uint32_t Event_id, s_i2c_driver_t * i2c_driver)
{
	i2c_driver->event = Event_id;
}
inline uint32_t getEvent(s_i2c_driver_t * i2c_driver)
{
	return i2c_driver->event;
}
