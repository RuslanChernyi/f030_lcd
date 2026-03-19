/*
 * logger.h
 *
 *  Created on: 9 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_LOGGER_H_
#define INC_LOGGER_H_

#include "log_buffer.h"
#include "main.h"

#define LOG_MSG_LEN 8
#define LOG(level, msg, module) log_write(level, msg, module, __LINE__)
#define PARAMETER_TABLE gsParamTable

/* sLogEntry_t */
typedef struct
{
	uint32_t timestamp;
	uint8_t logLevel;
	uint8_t module;
	uint16_t lineNumber;
	char logMessage[LOG_MSG_LEN];
}sLogEntry_t;

/* enLogLevel_t */
typedef enum
{
	LOG_ERROR,
	LOG_WARNING,
	LOG_INFO,
	LOG_DEBUG
}enLogLevel_t;



/* enModule_t */
typedef enum {
	INIT,
	UART,
	I2C,
	LOGGER,
	DISPLAY,
	INTERRUPT,
	MAIN
}enModule_t;

/* sMutableParam_t
 * Defines parameters that can be changed outside the program (usually by hand).
 * Things like voltage, current limit, pwm pulse width etc.
 */
typedef struct{
	uint8_t id;
	uint32_t previous_value;
	uint32_t current_value;
	uint32_t factory_value;
}sMutableParam_t;

/* sUnmutableParam_t
 * Defines parameters that cannot be changed outside the progaram.
 * Output from sensors, feedback etc.
 */
typedef struct{
	uint8_t id;
	uint32_t value;
}sUnmutableParam_t;

/* sParamTable_t */
typedef struct
{
	sMutableParam_t voltage;
	sUnmutableParam_t feedback_current;
	//sRingBuffer_t ring_buffer;
}sParamTable_t;


uint32_t log_init(sParamTable_t * table);
char * log_write(enLogLevel_t level, char * logMsg, enModule_t module, uint32_t line);
int32_t log_read(uint32_t amountOfLogsToRead);
int32_t log_push_EntryToBuffer(sLogEntry_t * log);

extern sParamTable_t gsParamTable;

#endif /* INC_LOGGER_H_ */
