/*
 * lcd_i2c.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef LCD_I2C_H_
#define LCD_I2C_H_

#include <stdint.h>

void LCD_INIT(void);
void LCD_CLEAR(void);
void LCD_SET_CURSOR(uint8_t row, uint8_t col);
void LCD_PRINT(const char *str);
#endif /* LCD_I2C_H_ */
