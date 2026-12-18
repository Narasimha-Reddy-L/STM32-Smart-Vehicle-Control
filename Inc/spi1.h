/*
 * spi1.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef SPI1_H_
#define SPI1_H_

#include <stdint.h>

void SPI1_INIT(void);
uint8_t SPI1_TRANSFER(uint8_t data);

void ADXL_CS_LOW(void);
void ADXL_CS_HIGH(void);


#endif /* SPI1_H_ */
