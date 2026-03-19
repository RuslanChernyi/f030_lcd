/*
 * logger.c
 *
 *  Created on: 9 бер. 2026 р.
 *      Author: UGK
 */

#include <log_buffer.h>
#include "main.h"
#include "logger.h"
#include "string.h"




sParamTable_t gsParamTable;

uint32_t log_init(sParamTable_t * table)
{
	memset(table, 0, sizeof(*table));
	return 0;
}

char * log_write(enLogLevel_t level, char * logMsg, enModule_t module, uint32_t line)
{
	sLogEntry_t logEntry = {0};
	logEntry.logLevel = level;
	logEntry.lineNumber = line;
	logEntry.module = module;
	logEntry.timestamp = HAL_GetTick();
	char * pLogInBuffer = strncpy(logEntry.logMessage, logMsg, LOG_MSG_LEN - 1);
//	logEntry.logMessage[LOG_MSG_LEN-1] = '\0';
	if (log_push_EntryToBuffer(&logEntry) <= 0)
	{
		return 0;
	}
	return pLogInBuffer;
}
int32_t log_read(uint32_t amountOfLogsToRead)
{
	sLogEntry_t logEntry = {0};
	for (uint32_t i = 0; i < amountOfLogsToRead; i++)
	{
		// Get log from the buffer. If no data there it should give EMPTY BUFFER error.
		// Should give error if array asked is bigger than entire buffer
		if (read_RingBuffer(&PARAMETER_TABLE.ring_buffer, (uint8_t *)&logEntry, sizeof(sLogEntry_t)) <= 0)
		{
			return error;
		}

		// Send formated message to channel defined in putchar function
//		printf("[Timestamp: %d]  ", logEntry.timestamp);
//		printf("Log level: %d, ", logEntry.logLevel);
//		printf("Module: %d, ", logEntry.module);
//		printf("Line number: %d\n", logEntry.lineNumber);
//		printf(logEntry.logMessage);
//		printf("\n");
	}
	return OK;
}

int32_t log_push_EntryToBuffer(sLogEntry_t * log)
{
	return write_RingBuffer(&PARAMETER_TABLE.ring_buffer, (uint8_t*)log, sizeof(sLogEntry_t));
}
