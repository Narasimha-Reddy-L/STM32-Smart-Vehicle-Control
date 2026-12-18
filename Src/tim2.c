#include "clocks.h"
#include "tim2.h"

void TIM2_INIT(void)
{
    /* TIM2 clock */
    RCC_APB1ENR |= (1U << 0);

    /*
       16 MHz / (15+1) = 1 MHz
       1 MHz / 1000 = 1 kHz PWM
    */
    TIM2_PSC = 15U;
    TIM2_ARR = 1000U;

    /*
       CH1 PWM mode 1
       CH2 PWM mode 1
    */
    TIM2_CCMR1 = 0;

    TIM2_CCMR1 |=
        (6U << 4)  |
        (1U << 3)  |
        (6U << 12) |
        (1U << 11);

    /* Enable CH1 + CH2 */
    TIM2_CCER =
        (1U << 0) |
        (1U << 4);

    TIM2_CCR1 = 0;
    TIM2_CCR2 = 0;

    /* Generate update */
    TIM2_EGR = 1U;

    /* Enable timer */
    TIM2_CR1 = 1U;
}

void TIM2_SET_SPEED(uint16_t left, uint16_t right)
{
    if (left > 1000U)
        left = 1000U;

    if (right > 1000U)
        right = 1000U;

    TIM2_CCR1 = left;
    TIM2_CCR2 = right;
}
