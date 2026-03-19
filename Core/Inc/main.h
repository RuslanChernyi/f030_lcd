/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
extern uint32_t gDelay_count;
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
#define MCP23017_WITH_LCD
#ifdef MCP23017_WITH_LCD
	#include <io_i2c.h>
	#include "lcd.h"
#endif

#define OLED_1306
#ifdef OLED_1306
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#endif

#define PRINTF
#ifdef PRINTF
#include "printf.h"
#endif

#include "logger.h"
#include "graph.h"
/* enErrorCodes_t */
typedef enum
{
	error = -128,
	BUFFER_OVERFLOW,
	BUFFER_EMPTY,
	LENGTH_BIGGER_THAN_BUFFER,
	NO_GRAPH_WITH_SUCH_VALUE,
	EMPTY_STRUCT,
	NO_GRAPHS_AVAILABLE,
	ALL_VALUES_ARE_THE_SAME,
	DMA_BUSY,
	OK = 1,
}enErrorCodes_t;
typedef enum{
	BYTE,
	HALF_WORD,
	WORD
}enDMADataSize_t;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
