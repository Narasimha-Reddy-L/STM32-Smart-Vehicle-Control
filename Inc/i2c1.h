/*
 * i2c1.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef I2C1_H_
#define I2C1_H_

#include <stdint.h>

void I2C1_INIT(void);

void I2C1_START(void);
void I2C1_STOP(void);

void I2C1_WRITE_BYTE(uint8_t data);

#endif /* I2C1_H_ */
