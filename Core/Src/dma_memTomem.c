/*
 * dma.c
 *
 *  Created on: 13 бер. 2026 р.
 *      Author: UGK
 */
#include <dma_memTomem.h>
#include "main.h"

#define DMA_TIMEOUT 5
enum{
	PeriphToMem,
	MemToPeriph,
}enDMADirection_t;
enum{
	LOW_PRIORITY,
	MEDIUM_PRIORIY,
	HIGH,
	VERY_HIGH
}enDmaPriority_t;

int32_t dma_MemToMem(uint32_t * source, uint32_t * destination, uint8_t sourceSize, uint8_t destinationSize, uint16_t size)
{	/* Check if dma is already enebled */
	if (DMA1_Channel1->CCR & DMA_CCR_EN)
	{
		return DMA_BUSY;
	}
	//uint8_t sourceSize = sizeof(source)/sizeof(uint8_t);
	//uint8_t destinationSize = sizeof(destination)/sizeof(uint8_t);
	/* Enable clock for dma */
	RCC->AHBENR |= RCC_AHBENR_DMAEN;
	DMA1_Channel1->CCR = 0;
	/* Check dma direction */
	if (DMA1_Channel1->CCR & DMA_CCR_DIR)
	{
		/* Source is memory */
		DMA1_Channel1->CMAR = (uint32_t)source;
		DMA1_Channel1->CCR |= sourceSize << DMA_CCR_MSIZE_Pos;
		/* Destination is peripheral */
		DMA1_Channel1->CPAR = (uint32_t)destination;
		DMA1_Channel1->CCR |= destinationSize << DMA_CCR_PSIZE_Pos;
	}
	else
	{
		/* Source is peripheral */
		DMA1_Channel1->CPAR = (uint32_t)source;
		DMA1_Channel1->CCR |= sourceSize << DMA_CCR_PSIZE_Pos;
		/* Destination is memory */
		DMA1_Channel1->CMAR = (uint32_t)destination;
		DMA1_Channel1->CCR |= destinationSize << DMA_CCR_MSIZE_Pos;
	}
	/* Set the amount of data to send */
	DMA1_Channel1->CNDTR = size;
	/* Configure channel */
	DMA1_Channel1->CCR |= DMA_CCR_MEM2MEM
			| DMA_CCR_MINC
			| DMA_CCR_PINC
			| LOW_PRIORITY << DMA_CCR_PL_Pos;
	/* Start dma */
	DMA1_Channel1->CCR |= DMA_CCR_EN;
	/* Wait till transfer is done */
	while((DMA1->ISR & DMA_ISR_TCIF1) == 0)
	{
		asm("nop");
	}
	/* Clear tranfer complite flag */
	DMA1->IFCR |= DMA_IFCR_CTCIF1;

	/* Disable DMA */
	DMA1_Channel1->CCR &= ~(DMA_CCR_EN);

	return OK;
}
//int32_t dma_MemToUART(DMA_Channel_TypeDef * dma_channel, USART_TypeDef * USARTx, uint32_t * source,  uint8_t sourceSize, uint16_t size)
//{	/* Check if dma is already enebled */
//	if (dma_channel->CCR & DMA_CCR_EN)
//	{
//		return DMA_BUSY;
//	}
//	//uint8_t sourceSize = sizeof(source)/sizeof(uint8_t);
//	//uint8_t destinationSize = sizeof(destination)/sizeof(uint8_t);
//	/* Enable clock for dma */
//	RCC->AHBENR |= RCC_AHBENR_DMAEN;
//
//	USARTx->CR3 = USART_CR3_DMAT;
//
//	dma_channel->CCR = 0;
//
//	/* Check USART data size: 8 or 9 bit */
//	/* If data size is 9 bits than dma_data_size has to be half-word(16bits) or word(32bits) */
//	if (USARTx->CR1 & USART_CR1_M)
//	{
//		dma_channel->CCR |= sourceSize << DMA_CCR_MSIZE_Pos;
//		dma_channel->CCR |= HALF_WORD << DMA_CCR_PSIZE_Pos;
//	}
//	else
//	{
//		dma_channel->CCR |= sourceSize << DMA_CCR_MSIZE_Pos;
//		dma_channel->CCR |= BYTE << DMA_CCR_PSIZE_Pos;
//	}
//
//	/* Set transfer direction */
//	dma_channel->CCR |= MemToPeriph << DMA_CCR_DIR_Pos;
//	/* Source is memory */
//	dma_channel->CMAR = (uint32_t)source;
//	/* Destination is peripheral */
//	dma_channel->CPAR = (uint32_t)USARTx->TDR;
//
//	/* Set the amount of data to send */
//	dma_channel->CNDTR = size;
//	/* Configure channel */
//	dma_channel->CCR |= DMA_CCR_MINC | (LOW_PRIORITY << DMA_CCR_PL_Pos);
//	/* Start dma */
//	dma_channel->CCR |= DMA_CCR_EN;
//	/* Wait till transfer is done */
////	while((DMA1->ISR & DMA_ISR_TCIF1) == 0)
////	{
////		asm("nop");
////	}
//	/* Clear tranfer complite flag */
//	DMA1->IFCR |= 1 << ((uint32_t)dma_channel - (uint32_t)DMA1_Channel1);
//
//	/* Disable DMA */
//	dma_channel->CCR &= ~(DMA_CCR_EN);
//
//	return OK;
//}
