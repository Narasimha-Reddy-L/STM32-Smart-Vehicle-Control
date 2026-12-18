/*
 * adxl345.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef ADXL345_H
#define ADXL345_H

#include <stdint.h>

void ADXL345_INIT(void);

uint8_t ADXL345_READ_ID(void);

void ADXL345_READ_ACCEL(
    int16_t *x,
    int16_t *y,
    int16_t *z
);

int32_t ADXL345_GET_MAGNITUDE(void);

#endif
