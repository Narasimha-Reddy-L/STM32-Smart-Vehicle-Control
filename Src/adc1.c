#include "clocks.h"
#include "adc1.h"

static volatile uint16_t adc_value = 0;
static volatile uint8_t adc_ready = 0;

void ADC1_INIT(void)
{
    /* ADC1 clock */
    RCC_APB2ENR |= (1U << 8);

    /* PA4 analog */
    GPIOA_MODER &= ~(3U << 8);
    GPIOA_MODER |=  (3U << 8);

    /* One conversion */
    ADC1_SQR1 = 0;

    /* Channel 2 */
    ADC1_SQR3 = 4U;

    /*
       Channel 2 is in SMPR2.
       SMP2 = bits 6:4
       111 = 480 cycles
    */
    ADC1_SMPR2 &= ~(7U << 12);
    ADC1_SMPR2 |=  (7U << 12);

    /* EOC interrupt */
    ADC1_CR1 |= (1U << 5);

    /* ADC ON */
    ADC1_CR2 |= (1U << 0);

    /* ADC interrupt IRQ18 */
    NVIC_ISER0 |= (1U << 18);
}

void ADC1_START(void)
{
    adc_ready = 0;

    /* SWSTART */
    ADC1_CR2 |= (1U << 30);
}

void ADC_IRQHandler(void)
{
    if (ADC1_SR & (1U << 1))
    {
        adc_value = (uint16_t)ADC1_DR;
        adc_ready = 1;
    }
}

uint8_t ADC1_DATA_READY(void)
{
    return adc_ready;
}

uint16_t ADC1_GET_VALUE(void)
{
    adc_ready = 0;
    return adc_value;
}
