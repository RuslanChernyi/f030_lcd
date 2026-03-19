/*
 * i2c_io_extender.h
 *
 *  Created on: 27 лют. 2026 р.
 *      Author: UGK
 */

#ifndef INC_IO_I2C_H_
#define INC_IO_I2C_H_

#include "main.h"

#ifdef MCP23017_WITH_LCD
	#define MCP23017_SLAVE_ADDRESS 0x40
	//#define MCP23017_BANK_1

	#ifndef MCP23017_BANK_1

		#define EIODIRA 	0x00
		#define EIODIRB 	0x01
		#define EGPIOA 		0x12
		#define EGPIOB 		0x13
		#define EOLATA 		0x14
		#define EOLATB 		0x15

	#endif
#endif
extern I2C_HandleTypeDef hi2c1;
#ifndef I2C_HANDLE
	#define I2C_HANDLE &hi2c1
#endif

uint32_t ext_write_A(uint8_t byte);
uint32_t ext_write_B(uint8_t byte);

uint32_t ext_read_A(uint8_t pin, uint8_t * byte);
uint32_t ext_read_B(uint8_t pin, uint8_t * byte);

uint32_t initialize_extender(void);

#endif /* INC_IO_I2C_H_ */
