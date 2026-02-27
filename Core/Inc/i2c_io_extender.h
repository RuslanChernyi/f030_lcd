/*
 * i2c_io_extender.h
 *
 *  Created on: 27 лют. 2026 р.
 *      Author: UGK
 */

#ifndef INC_I2C_IO_EXTENDER_H_
#define INC_I2C_IO_EXTENDER_H_

uint32_t ext_write_to_register(uint8_t slave_address, uint8_t register_address, uint8_t value);
uint32_t ext_write_to_register_seq(uint8_t slave_address, uint8_t register_address, uint8_t * buffer, uint8_t byte_amount);
uint32_t ext_read_from_register(uint8_t slave_address, uint8_t register_address, uint8_t * buffer, uint8_t byte_amount);
uint32_t initialize_extender(void);

#endif /* INC_I2C_IO_EXTENDER_H_ */
