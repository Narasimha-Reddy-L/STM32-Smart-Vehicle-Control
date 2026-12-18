#include "clocks.h"
#include "i2c1.h"

void I2C1_INIT(void)
{
    RCC_APB1ENR |= (1U << 21);

      // Standard mode 100 kHz

    I2C1_CR1 = 0;

    I2C1_CR2 = 16U; //16 MHz APB1

    I2C1_CCR = 80U; //CCR = 80

    I2C1_TRISE = 17U;

    I2C1_CR1 |= (1U << 0);
}

void I2C1_START(void)
{
    I2C1_CR1 |= (1U << 8);

    while (!(I2C1_SR1 & (1U << 0)))
    {
    }
}

void I2C1_STOP(void)
{
    I2C1_CR1 |= (1U << 9);
}

void I2C1_WRITE_BYTE(uint8_t data)
{
    I2C1_DR = data;

    while (!(I2C1_SR1 & (1U << 7)))
    {
    }
}
