/*
 * ring_buffer.h
 *
 *  Created on: 12 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_LOG_BUFFER_H_
#define INC_LOG_BUFFER_H_

#include "logger.h"
#include "main.h"

#define LOG_BUFFER_SIZE	(40*4) // 0x28 is the size of the log entry

/* sRingBuffer_t */
typedef struct
{
	uint8_t buffer[LOG_BUFFER_SIZE];
	uint32_t head;	// Write position
	uint32_t tail;	// Read position
	uint32_t count; // elements in buffer
}sRingBuffer_t;


int32_t buffer_push(sRingBuffer_t * rb, uint8_t byte);
int32_t buffer_pop(sRingBuffer_t * rb, uint8_t * pByte);
int32_t write_RingBuffer(sRingBuffer_t * rb, uint8_t * data, uint32_t length);
int32_t read_RingBuffer(sRingBuffer_t * rb, uint8_t * pData, uint32_t length);
int32_t create_RingBuffer(sRingBuffer_t * ring);






#endif /* INC_LOG_BUFFER_H_ */
