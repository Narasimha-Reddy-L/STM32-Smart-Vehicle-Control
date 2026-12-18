#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

void GPIO_INIT(void);

void LED_LEFT_ON(void);
void LED_LEFT_OFF(void);

void LED_RIGHT_ON(void);
void LED_RIGHT_OFF(void);

void HEADLIGHT_ON(void);
void HEADLIGHT_OFF(void);

#endif
