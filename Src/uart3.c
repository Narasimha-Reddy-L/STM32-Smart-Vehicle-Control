#include "clocks.h"
#include "uart3.h"
#include "config.h"

void UART3_INIT(void)
{
    RCC_APB1ENR |= (1U << 18);

    /* 16 MHz / 9600 */
    USART3_BRR = 0x683U;

    /* UE + TE + RE */
    USART3_CR1 =
        (1U << 13) |
        (1U << 3)  |
        (1U << 2);

    USART3_CR2 = 0;
    USART3_CR3 = 0;
}

uint8_t UART3_DATA_AVAILABLE(void)
{
    return (USART3_SR & (1U << 5)) ? 1U : 0U;
}

char UART3_READ(void)
{
    return (char)(USART3_DR & 0xFFU);
}

void UART3_SEND(char c)
{
    while (!(USART3_SR & (1U << 7)))
    {
    }

    USART3_DR = (uint32_t)c;
}

void UART3_SEND_STRING(const char *str)
{
    while (*str)
    {
        UART3_SEND(*str++);
    }
}
