/*
 * timeout.h
 *
 *  Created on: 16 бер. 2026 р.
 *      Author: UGK
 */

#ifndef INC_TIMEOUT_H_
#define INC_TIMEOUT_H_

void systick_handler(void);
uint32_t get_systick_ms(void);
int32_t timeout_ms(uint32_t start, uint32_t timeout_ms);


#endif /* INC_TIMEOUT_H_ */
