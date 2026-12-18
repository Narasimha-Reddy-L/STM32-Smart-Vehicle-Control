/*
 * systick.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stdint.h>

void SYSTICK_INIT(void);
uint32_t SYSTICK_GET(void);
//uint16_t led_count = 0;


#endif /* SYSTICK_H_ */
