/*
 * uart3.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef UART3_H_
#define UART3_H_

#include <stdint.h>

void UART3_INIT(void);
uint8_t UART3_DATA_AVAILABLE(void);
char UART3_READ(void);
void UART3_SEND(char c);
void UART3_SEND_STRING(const char *str);

#endif /* UART3_H_ */
