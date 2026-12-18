#include "clocks.h"
#include "systick.h"
#include "config.h"

static volatile uint32_t system_tick = 0;

void SYSTICK_INIT(void)
{
    SYST_RVR = (SYSCLK_HZ / 1000U) - 1U;
    SYST_CVR = 0;

    SYST_CSR = 7U; //Enable: bit0 = ENABLE,  bit1 = TICKINT, bit2 = CLKSOURCE
}

void SysTick_Handler(void)
{
    system_tick++;
}

uint32_t SYSTICK_GET(void)
{
    return system_tick;
}
