/*
 * dma.h
 *
 *  Created on: 13 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_DMA_MEMTOMEM_H_
#define INC_DMA_MEMTOMEM_H_
#include "main.h"


int32_t dma_MemToMem(uint32_t * source, uint32_t * destination, uint8_t sourceSize, uint8_t destinationSize, uint16_t size);
int32_t dma_MemToUART(DMA_Channel_TypeDef * dma_channel, USART_TypeDef * USARTx,
		uint32_t * source,  uint8_t sourceSize, uint16_t size);

#endif /* INC_DMA_MEMTOMEM_H_ */
