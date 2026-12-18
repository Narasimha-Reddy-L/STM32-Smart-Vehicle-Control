#include "clocks.h"
#include "spi1.h"

void SPI1_INIT(void)
{
    /* SPI1 clock */
    RCC_APB2ENR |= (1U << 12);

    /*
       SPI1:
       Master
       CPOL = 1
       CPHA = 1
       Software NSS
    */
    SPI1_CR1 = 0;

    SPI1_CR1 |=
        (1U << 2)  |   /* MSTR */
        (1U << 1)  |   /* CPOL */
        (1U << 0)  |   /* CPHA */
        (1U << 9)  |   /* SSM */
        (1U << 8);     /* SSI */

    /* SPI clock divider */
    SPI1_CR1 |= (3U << 3);

    /* Enable SPI */
    SPI1_CR1 |= (1U << 6);
}

uint8_t SPI1_TRANSFER(uint8_t data)
{
    while (!(SPI1_SR & (1U << 1)))
    {
    }

    SPI1_DR = data;

    while (!(SPI1_SR & (1U << 0)))
    {
    }

    return (uint8_t)SPI1_DR;
}

void ADXL_CS_LOW(void)
{
    GPIOC_ODR &= ~(1U << 3);
}

void ADXL_CS_HIGH(void)
{
    GPIOC_ODR |= (1U << 3);
}
