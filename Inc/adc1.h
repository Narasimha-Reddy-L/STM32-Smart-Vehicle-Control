/*
 * adc1.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef ADC1_H_
#define ADC1_H_

#include <stdint.h>

void ADC1_INIT(void);
void ADC1_START(void);

uint8_t ADC1_DATA_READY(void);
uint16_t ADC1_GET_VALUE(void);

#endif /* ADC1_H_ */
