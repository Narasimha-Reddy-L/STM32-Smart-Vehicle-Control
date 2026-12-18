#include "clocks.h"
#include "gpio.h"

void GPIO_INIT(void)
{
    /* Enable GPIOA, GPIOB, GPIOC */
    RCC_AHB1ENR |= (1U << 0);
    RCC_AHB1ENR |= (1U << 1);
    RCC_AHB1ENR |= (1U << 2);

    /* ------------------------------------------------
       PA0 = TIM2_CH1
       PA1 = TIM2_CH2
       PA5 = SPI1_SCK
       PA6 = SPI1_MISO
       PA7 = SPI1_MOSI
       ------------------------------------------------ */

    GPIOA_MODER &= ~(
        (3U << 0) |
        (3U << 2) |
        (3U << 10) |
        (3U << 12) |
        (3U << 14)
    );

    GPIOA_MODER |= (
        (2U << 0) |
        (2U << 2) |
        (2U << 10) |
        (2U << 12) |
        (2U << 14)
    );

    /* PA0/PA1 AF1 TIM2 */
    GPIOA_AFRL &= ~((0xFU << 0) | (0xFU << 4));
    GPIOA_AFRL |=  ((1U << 0) | (1U << 4));

    /* PA5-PA7 AF5 SPI1 */
    GPIOA_AFRL &= ~(
        (0xFU << 20) |
        (0xFU << 24) |
        (0xFU << 28)
    );

    GPIOA_AFRL |= (
        (5U << 20) |
        (5U << 24) |
        (5U << 28)
    );

    /* ------------------------------------------------
       PA4 = ADC1_IN2
       ------------------------------------------------ */

    GPIOA_MODER &= ~(3U << 8);
    GPIOA_MODER |=  (3U << 8);

    /* ------------------------------------------------
       PB0-PB3 = Motor direction
       PB6/PB7 = I2C1
       ------------------------------------------------ */

    GPIOB_MODER &= ~(
        (3U << 0) |
        (3U << 2) |
        (3U << 4) |
        (3U << 6)
    );

    GPIOB_MODER |= (
        (1U << 0) |
        (1U << 2) |
        (1U << 4) |
        (1U << 6)
    );

    GPIOB_MODER &= ~(
        (3U << 12) |
        (3U << 14)
    );

    GPIOB_MODER |= (
        (2U << 12) |
        (2U << 14)
    );

    GPIOB_OTYPER |= (1U << 6) | (1U << 7);

    GPIOB_AFRL &= ~(
        (0xFU << 24) |
        (0xFU << 28)
    );

    GPIOB_AFRL |= (
        (4U << 24) |
        (4U << 28)
    );

    /* ------------------------------------------------
       PC1 = Headlight
       PC3 = ADXL345 CS
       PC10 = USART3 TX
       PC11 = USART3 RX
       PC12 = Right LED
       PC13 = Left LED
       ------------------------------------------------ */

    GPIOC_MODER &= ~(
        (3U << 2) |
        (3U << 6) |
        (3U << 20) |
        (3U << 22) |
        (3U << 24) |
        (3U << 26)
    );

    GPIOC_MODER |= (
        (1U << 2) |
        (1U << 6) |
        (2U << 20) |
        (2U << 22) |
        (1U << 24) |
        (1U << 26)
    );

    /* USART3 AF7 */
    GPIOC_AFRH &= ~(
        (0xFU << 8) |
        (0xFU << 12)
    );

    GPIOC_AFRH |= (
        (7U << 8) |
        (7U << 12)
    );

    /* ADXL345 CS HIGH initially */
    GPIOC_ODR |= (1U << 3);

    /* All LEDs OFF */
    GPIOC_ODR &= ~(
        (1U << 1) |
        (1U << 12) |
        (1U << 13)
    );

    /* Motor outputs LOW */
    GPIOB_ODR &= ~0x0FU;
}

void LED_LEFT_ON(void)
{
    GPIOC_ODR |= (1U << 13);
}

void LED_LEFT_OFF(void)
{
    GPIOC_ODR &= ~(1U << 13);
}

void LED_RIGHT_ON(void)
{
    GPIOC_ODR |= (1U << 12);
}

void LED_RIGHT_OFF(void)
{
    GPIOC_ODR &= ~(1U << 12);
}

void HEADLIGHT_ON(void)
{
    GPIOC_ODR |= (1U << 1);
}

void HEADLIGHT_OFF(void)
{
    GPIOC_ODR &= ~(1U << 1);
}
