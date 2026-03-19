/*
 * graph.h
 *
 *  Created on: 11 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_GRAPH_H_
#define INC_GRAPH_H_

#include "main.h"


#define GRAPH_BUFFER_SIZE	SSD1306_WIDTH
#define MAX_GRAPHS 2

typedef struct{
	uint32_t x;
	uint32_t y;
}sPointOnGraph_t;

typedef struct
{
	uint16_t values[GRAPH_BUFFER_SIZE];
	uint8_t write_index;
	uint8_t overflow_flag;
	uint16_t min_value;
	uint16_t max_value;
	uint8_t graph_id;
	uint8_t value_id;
}sGraphBuffer_t;

typedef struct{
	sGraphBuffer_t graphs[MAX_GRAPHS];
	uint8_t howMuchActiveGraphs;
	uint8_t display_height;
	uint8_t display_width;
}sGraphManager;

int8_t graph_manager_init(sGraphManager *manager, uint16_t width, uint16_t height);
int8_t graph_add_value(sGraphManager *manager, uint8_t graph_id, uint16_t value);
int8_t graph_render(sGraphManager * manager, uint8_t graph_id, uint8_t * framebuffer, uint32_t y_offset, uint32_t height);
int8_t graph_create(sGraphManager *manager, uint8_t graph_id, uint8_t value_id);
int8_t graph_reset(sGraphManager *manager, uint8_t graph_id);


#endif /* INC_GRAPH_H_ */
