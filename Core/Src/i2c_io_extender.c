/*
 * IO_extender.c
 *
 *  Created on: 27 лют. 2026 р.
 *      Author: UGK
 */
#include "main.h"
#include "i2c_io_extender.h"

extern I2C_HandleTypeDef hi2c1;

#ifndef I2C_HANDLE
	#define I2C_HANDLE &hi2c1
#endif

static uint32_t ext_write_to_register(uint8_t slave_address, uint8_t register_address, uint8_t value);
static uint32_t ext_write_to_register_seq(uint8_t slave_address, uint8_t register_address, uint8_t * buffer, uint8_t byte_amount);
static uint32_t ext_read_from_register(uint8_t slave_address, uint8_t register_address, uint8_t * buffer, uint8_t byte_amount);


uint32_t i2c_error = 0;

uint32_t initialize_extender(void)
{
	uint8_t buf[2] = {0};
	// Set every GPIOA/B pins to output (Default value: 0xFF - every pin is an input)
	ext_write_to_register_seq(MCP23017_SLAVE_ADDRESS, EIODIRA, buf, 2);
	while((ext_read_from_register(MCP23017_SLAVE_ADDRESS, EIODIRA, buf, 2) != HAL_OK))
	{
		asm("nop");
	}
	//ext_write_to_register_seq(MCP23017_SLAVE_ADDRESS, EOLATA, buf, 2);
	HAL_NVIC_EnableIRQ(TIM6_IRQn);
	return i2c_error;
}


uint32_t ext_write_A(uint8_t byte)
{
	ext_write_to_register(MCP23017_SLAVE_ADDRESS, EOLATA, byte);
	return i2c_error;
}
uint32_t ext_write_B(uint8_t byte)
{
	ext_write_to_register(MCP23017_SLAVE_ADDRESS, EOLATB, byte);
	return i2c_error;
}
uint32_t ext_read_A(uint8_t pin, uint8_t * byte)
{
	ext_write_to_register(MCP23017_SLAVE_ADDRESS, EIODIRA, pin);
	ext_read_from_register(MCP23017_SLAVE_ADDRESS, EGPIOA, byte, 1);
	ext_write_to_register(MCP23017_SLAVE_ADDRESS, EIODIRA, 0);
	return i2c_error;
}
uint32_t ext_read_B(uint8_t pin, uint8_t * byte)
{

	ext_write_to_register(MCP23017_SLAVE_ADDRESS, EIODIRB, 0Xff);
	ext_read_from_register(MCP23017_SLAVE_ADDRESS, EGPIOB, byte, 1);
	ext_write_to_register(MCP23017_SLAVE_ADDRESS, EIODIRB, 0);
	return i2c_error;
}

uint32_t ext_write_to_register(uint8_t slave_address, uint8_t register_address, uint8_t value)
{
	i2c_error = 0;
	uint8_t buf[2] = {0};
	buf[0] = register_address;
	buf[1] = value;
	if(HAL_I2C_Master_Transmit_DMA(I2C_HANDLE, slave_address, buf, 2) != HAL_OK)
	{
		i2c_error = 1;
	}
	while (HAL_I2C_GetState(I2C_HANDLE) != HAL_I2C_STATE_READY)
	{	asm("nop");	}
	return i2c_error;
}
uint32_t ext_read_from_register(uint8_t slave_address, uint8_t register_address, uint8_t * buffer, uint8_t byte_amount)
{
	uint8_t reg_addr = register_address;
	i2c_error = 0;
	if(HAL_I2C_Master_Transmit_DMA(I2C_HANDLE, slave_address, &reg_addr, 1) != HAL_OK)
	{	i2c_error = 3;	}
	while (HAL_I2C_GetState(I2C_HANDLE) != HAL_I2C_STATE_READY)
	{ asm("nop");	}
	if(HAL_I2C_Master_Receive_DMA(I2C_HANDLE, slave_address, buffer, byte_amount) != HAL_OK)
	{	i2c_error = 4;	}
	while (HAL_I2C_GetState(I2C_HANDLE) != HAL_I2C_STATE_READY)
	{ asm("nop"); }
	return i2c_error;
}
uint32_t ext_write_to_register_seq(uint8_t slave_address, uint8_t register_address, uint8_t * buffer, uint8_t byte_amount)
{
	i2c_error = 0;
	uint8_t buff[3] = {0};
	buff[0] = register_address;
	for (int i = 0; i < byte_amount; i++)
	{ buff[i+1] = *(buffer+i); }
	if(HAL_I2C_Master_Transmit_DMA(I2C_HANDLE, slave_address, buff, byte_amount+1) != HAL_OK)
	{ i2c_error = 6; }
	while (HAL_I2C_GetState(I2C_HANDLE) != HAL_I2C_STATE_READY)
	{ asm("nop"); }
	return i2c_error;
}




