#include "clocks.h"
#include "lcd_i2c.h"
#include "i2c1.h"
#include "config.h"

#define LCD_RS 0x01
#define LCD_RW 0x02
#define LCD_EN 0x04
#define LCD_BL 0x08

static void LCD_EXPANDER_WRITE(uint8_t data)
{
    I2C1_START();

    I2C1_DR = (LCD_ADDR << 1);

    while (!(I2C1_SR1 & (1U << 1)))
    {
    }

    (void)I2C1_SR2;

    I2C1_WRITE_BYTE(data | LCD_BL);

    I2C1_STOP();
}

static void LCD_PULSE(uint8_t data)
{
    LCD_EXPANDER_WRITE(data | LCD_EN);
    LCD_EXPANDER_WRITE(data & ~LCD_EN);
}

static void LCD_NIBBLE(uint8_t nibble, uint8_t rs)
{
    uint8_t data = (nibble & 0xF0);

    if (rs)
        data |= LCD_RS;

    LCD_PULSE(data);
}

static void LCD_BYTE(uint8_t data, uint8_t rs)
{
    LCD_NIBBLE(data & 0xF0, rs);
    LCD_NIBBLE((data << 4) & 0xF0, rs);
}

static void LCD_COMMAND(uint8_t cmd)
{
    LCD_BYTE(cmd, 0);
}

static void LCD_DATA(uint8_t data)
{
    LCD_BYTE(data, 1);
}

void LCD_INIT(void)
{
    I2C1_INIT();

    LCD_NIBBLE(0x30, 0);
    LCD_NIBBLE(0x30, 0);
    LCD_NIBBLE(0x20, 0);

    LCD_COMMAND(0x28);
    LCD_COMMAND(0x0C);
    LCD_COMMAND(0x06);
    LCD_COMMAND(0x01);
}

void LCD_CLEAR(void)
{
    LCD_COMMAND(0x01);
}

void LCD_SET_CURSOR(uint8_t row, uint8_t col)
{
    static const uint8_t row_address[4] =
    {
        0x00,
        0x40,
        0x14,
        0x54
    };

    if (row > 3)
        return;

    if (col > 19)
        return;

    LCD_COMMAND(0x80 |(row_address[row] + col));
}

void LCD_PRINT(const char *str)
{
    while (*str)
    {
        LCD_DATA(*str++);
    }
}
