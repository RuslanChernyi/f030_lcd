/*
 * graph.c
 *
 *  Created on: 11 бер. 2026 р.
 *      Author: UGK
 */

#include "graph.h"
#include <string.h>

int8_t graph_manager_init(sGraphManager * manager, uint16_t width, uint16_t height)
{
	if(manager == NULL)
	{
		return EMPTY_STRUCT;
	}
	manager->display_width = width;
	manager->display_height = height;
	manager->howMuchActiveGraphs = 0;
	//Fill graph arrays with zeroes
	memset(manager->graphs, 0, sizeof(*manager->graphs)*MAX_GRAPHS);
	return OK;
}

int8_t graph_create(sGraphManager * manager, uint8_t graph_id, uint8_t value_id)
{
	if(manager == NULL)
	{
		return EMPTY_STRUCT;
	}
	/* Check for empty graphs */
	if (manager->howMuchActiveGraphs >= MAX_GRAPHS)
	{
		return NO_GRAPHS_AVAILABLE;
	}
	/******************/
	/* Get empty graph */
	sGraphBuffer_t * pGraph = NULL;

	for(int i = 0; i <= MAX_GRAPHS; i++)
	{
		if(manager->graphs[i].value_id == 0)
		{
			pGraph = &manager->graphs[i];
			break;

		}
	}
	pGraph->value_id = value_id;
	pGraph->graph_id = graph_id;
	pGraph->write_index = 0;
	pGraph->overflow_flag = 0;
	pGraph->min_value = 0xFFFF;
	pGraph->max_value = 0;
	pGraph->graph_id = graph_id;
	memset(pGraph->values, 0, sizeof(pGraph->values));
	manager->howMuchActiveGraphs++;
	return OK;
}

int8_t graph_add_value(sGraphManager * manager, uint8_t value_id, uint16_t value)
{
	if(manager == NULL)
	{
		return EMPTY_STRUCT;
	}
	/* Find a graph with needed value and save pointer to it.
	 * Otherwise return an error
	 */
	sGraphBuffer_t * pGraph = NULL;
	for(int i = 0; i < manager->howMuchActiveGraphs; i++)
	{
		if(manager->graphs[i].value_id == value_id)
		{
			pGraph = &manager->graphs[i];
			break;
		}
	}
	if(pGraph == NULL)
	{
		return NO_GRAPH_WITH_SUCH_VALUE;
	}
	/*
	 * Save value to the corresponding graph
	 */
	pGraph->values[pGraph->write_index] = value;

	/*
	 * Set either min or max values in the graph
	 */
	if(value > pGraph->max_value)
	{
		pGraph->max_value = value;
	}
	if(value < pGraph->min_value)
	{
		pGraph->min_value = value;
	}
	/****************************/
	pGraph->write_index++;
	/* Check for wraping */
	if(pGraph->write_index >= GRAPH_BUFFER_SIZE)
	{
		pGraph->write_index = 0;
		pGraph->overflow_flag = 1;
	}

	return OK;
}

int8_t graph_reset(sGraphManager * manager, uint8_t graph_id)
{
	if(manager == NULL)
	{
		return EMPTY_STRUCT;
	}
	sGraphBuffer_t * pGraph = &manager->graphs[graph_id];
	//pGraph->graph_id = 0;
	pGraph->max_value = 0;
	pGraph->min_value = 0xFFFF;
	pGraph->overflow_flag = 0;
	//pGraph->value_id = 0;
	pGraph->write_index = 0;
	memset(pGraph->values, 0, sizeof(pGraph->values));
	return OK;
}

//int8_t graph_render(sGraphManager * manager, uint8_t graph_id, uint8_t * framebuffer, uint32_t y_offset, uint32_t height)
//{
//	if(manager == NULL || framebuffer == NULL)
//	{
//		return EMPTY_STRUCT;
//	}
//	sGraphBuffer_t * pGraph = NULL;
//	pGraph = &manager->graphs[graph_id];
//	if(pGraph->max_value == pGraph->min_value)
//	{
//		return ALL_VALUES_ARE_THE_SAME;
//	}
//	uint32_t value_range = pGraph->max_value - pGraph->min_value;
//	/* Either draw the whole Graph or draw up to the current value of the index */
//	uint32_t numberOfpoints = pGraph->overflow_flag ? GRAPH_BUFFER_SIZE : pGraph->write_index;
//	for (int x = 0; x < numberOfpoints-1; x++)
//	{
//		uint8_t x1 = (pGraph->write_index + x) & GRAPH_BUFFER_SIZE;
//		uint8_t x2 = (pGraph->write_index + x + 1) & GRAPH_BUFFER_SIZE;
//
//		uint16_t y_val1 = pGraph->values[x1];
//		uint16_t y_val2 = pGraph->values[x2];
//
//		float scale = manager->display_height / pGraph->max_value;
//		uint8_t y_val1_scaled = y_val1 * scale;
//		uint8_t y_val2_scaled = y_val2 * scale;
//	}
//
//
//}
