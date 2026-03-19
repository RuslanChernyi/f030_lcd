/*
 * Ring_buffer.c
 *
 *  Created on: 12 бер. 2026 р.
 *      Author: UGK
 */
#include "log_buffer.h"
#include "main.h"
#include "logger.h"
#include <string.h>
typedef enum{
	LOG_BUFFER_IS_FULL = -30,
	LOG_BUFFER_IS_EMPTY,
	LOG_BUFFER_NO_STRUCT,
	LOG_BUFFER_NO_ERROR = 0
}enLogErrorCodes_t;

int32_t  create_RingBuffer(sRingBuffer_t * buffer)
{
	if(buffer == NULL) return LOG_BUFFER_NO_STRUCT;
	// initialize buffer to 0
	memset(buffer->buffer, 0, LOG_BUFFER_SIZE);
	buffer->head = 0;
	buffer->tail = 0;
	buffer->count = 0;
	return 0;
}
/* Write an array of (length) bytes to a ring buffer
	 * inputParam:
	 * rb - pointer to the buffer
	 * data - pointer to an array with from which to take data
	 * length - amount of bytes to write to the ring buffer
	 */
int32_t write_RingBuffer(sRingBuffer_t * buffer, uint8_t * data, uint32_t length){

	// Check if length isn't bigger than the buffer
	if (length > LOG_BUFFER_SIZE)
	{
		return LENGTH_BIGGER_THAN_BUFFER;
	}
	uint32_t err = 0;
	for(uint32_t i = 0; i != length; i++)
	{
		err = buffer_push(buffer, data[i]);
	}
	return err;
}
/* Read from the ring buffer an array of (length) bytes
	 * inputParam:
	 * rb - pointer to the buffer
	 * pData - pointer to an array where to write read data
	 * length - amount of bytes to read from the ring buffer
	 */
int32_t read_RingBuffer(sRingBuffer_t * buffer, uint8_t * pData, uint32_t length){
	// Check if length isn't bigger than the buffer
	if (length > LOG_BUFFER_SIZE) return LENGTH_BIGGER_THAN_BUFFER;
	uint32_t err = 0;
	for(uint32_t i = 0; i < length; i++)
	{
		err = buffer_pop(buffer, pData+i);
	}
	return err;
}
/* Write a byte to a ring buffer
	 * inputParam:
	 * rb - pointer to the ring buffer
	 * byte - byte that you want to write to the ring buffer
	 */
int32_t buffer_push(sRingBuffer_t * buffer, uint8_t byte){


	if(buffer->count >= LOG_BUFFER_SIZE)
	{
		return LOG_BUFFER_IS_FULL;
	}
	buffer->buffer[buffer->head] = byte;
	buffer->head = (buffer->head + 1) % LOG_BUFFER_SIZE;
	buffer->count++;
	return LOG_BUFFER_NO_ERROR;
}
/* Read a byte from a ring buffer
	 * inputParam:
	 * rb - pointer to the ring buffer
	 * pByte - pointer to the byte to which to write next byte from the ring buffer
	 */
int32_t buffer_pop(sRingBuffer_t * buffer, uint8_t * pByte){

	if(buffer->count <= 0)
	{
		return LOG_BUFFER_IS_EMPTY;
	}
	*pByte = buffer->buffer[buffer->tail];
	buffer->tail = (buffer->tail + 1) % LOG_BUFFER_SIZE;
	buffer->count--;
	return LOG_BUFFER_NO_ERROR;
}
