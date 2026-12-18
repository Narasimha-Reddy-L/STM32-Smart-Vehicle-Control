/*
 * clocks.h
 *
 *  Created on: 31-Oct-2026
 *      Author: NARASIMHA_REDDY
 */

#ifndef CLOCKS_H_
#define CLOCKS_H_

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))
#define REG16(addr) (*(volatile uint16_t *)(addr))

/* ================= RCC ================= */

#define RCC_BASE        0x40023800UL

#define RCC_AHB1ENR     REG32(RCC_BASE + 0x30)
#define RCC_APB1ENR     REG32(RCC_BASE + 0x40)
#define RCC_APB2ENR     REG32(RCC_BASE + 0x44)

/* ================= GPIO ================= */

#define GPIOA_BASE      0x40020000UL
#define GPIOB_BASE      0x40020400UL
#define GPIOC_BASE      0x40020800UL

#define GPIOA_MODER     REG32(GPIOA_BASE + 0x00)
#define GPIOA_OTYPER    REG32(GPIOA_BASE + 0x04)
#define GPIOA_OSPEEDR   REG32(GPIOA_BASE + 0x08)
#define GPIOA_PUPDR     REG32(GPIOA_BASE + 0x0C)
#define GPIOA_IDR       REG32(GPIOA_BASE + 0x10)
#define GPIOA_ODR       REG32(GPIOA_BASE + 0x14)
#define GPIOA_AFRL      REG32(GPIOA_BASE + 0x20)
#define GPIOA_AFRH      REG32(GPIOA_BASE + 0x24)

#define GPIOB_MODER     REG32(GPIOB_BASE + 0x00)
#define GPIOB_OTYPER    REG32(GPIOB_BASE + 0x04)
#define GPIOB_OSPEEDR   REG32(GPIOB_BASE + 0x08)
#define GPIOB_PUPDR     REG32(GPIOB_BASE + 0x0C)
#define GPIOB_IDR       REG32(GPIOB_BASE + 0x10)
#define GPIOB_ODR       REG32(GPIOB_BASE + 0x14)
#define GPIOB_AFRL      REG32(GPIOB_BASE + 0x20)
#define GPIOB_AFRH      REG32(GPIOB_BASE + 0x24)

#define GPIOC_MODER     REG32(GPIOC_BASE + 0x00)
#define GPIOC_OTYPER    REG32(GPIOC_BASE + 0x04)
#define GPIOC_OSPEEDR   REG32(GPIOC_BASE + 0x08)
#define GPIOC_PUPDR     REG32(GPIOC_BASE + 0x0C)
#define GPIOC_IDR       REG32(GPIOC_BASE + 0x10)
#define GPIOC_ODR       REG32(GPIOC_BASE + 0x14)
#define GPIOC_AFRL      REG32(GPIOC_BASE + 0x20)
#define GPIOC_AFRH      REG32(GPIOC_BASE + 0x24)

/* ================= SPI1 ================= */

#define SPI1_BASE       0x40013000UL

#define SPI1_CR1        REG32(SPI1_BASE + 0x00)
#define SPI1_CR2        REG32(SPI1_BASE + 0x04)
#define SPI1_SR         REG32(SPI1_BASE + 0x08)
#define SPI1_DR         REG32(SPI1_BASE + 0x0C)

/* ================= USART3 ================= */

#define USART3_BASE     0x40004800UL

#define USART3_SR       REG32(USART3_BASE + 0x00)
#define USART3_DR       REG32(USART3_BASE + 0x04)
#define USART3_BRR      REG32(USART3_BASE + 0x08)
#define USART3_CR1      REG32(USART3_BASE + 0x0C)
#define USART3_CR2      REG32(USART3_BASE + 0x10)
#define USART3_CR3      REG32(USART3_BASE + 0x14)

/* ================= I2C1 ================= */

#define I2C1_BASE       0x40005400UL

#define I2C1_CR1        REG32(I2C1_BASE + 0x00)
#define I2C1_CR2        REG32(I2C1_BASE + 0x04)
#define I2C1_OAR1       REG32(I2C1_BASE + 0x08)
#define I2C1_DR         REG32(I2C1_BASE + 0x10)
#define I2C1_SR1        REG32(I2C1_BASE + 0x14)
#define I2C1_SR2        REG32(I2C1_BASE + 0x18)
#define I2C1_CCR        REG32(I2C1_BASE + 0x1C)
#define I2C1_TRISE      REG32(I2C1_BASE + 0x20)

/* ================= ADC1 ================= */

#define ADC1_BASE       0x40012000UL

#define ADC1_SR         REG32(ADC1_BASE + 0x00)
#define ADC1_CR1        REG32(ADC1_BASE + 0x04)
#define ADC1_CR2        REG32(ADC1_BASE + 0x08)
#define ADC1_SMPR1      REG32(ADC1_BASE + 0x0C)
#define ADC1_SMPR2      REG32(ADC1_BASE + 0x10)
#define ADC1_SQR1       REG32(ADC1_BASE + 0x2C)
#define ADC1_SQR2       REG32(ADC1_BASE + 0x30)
#define ADC1_SQR3       REG32(ADC1_BASE + 0x34)
#define ADC1_DR         REG32(ADC1_BASE + 0x4C)

/* ================= TIM2 ================= */

#define TIM2_BASE       0x40000000UL

#define TIM2_CR1        REG32(TIM2_BASE + 0x00)
#define TIM2_EGR        REG32(TIM2_BASE + 0x14)
#define TIM2_CCMR1      REG32(TIM2_BASE + 0x18)
#define TIM2_CCMR2      REG32(TIM2_BASE + 0x1C)
#define TIM2_CCER       REG32(TIM2_BASE + 0x20)
#define TIM2_PSC        REG32(TIM2_BASE + 0x28)
#define TIM2_ARR        REG32(TIM2_BASE + 0x2C)
#define TIM2_CCR1       REG32(TIM2_BASE + 0x34)
#define TIM2_CCR2       REG32(TIM2_BASE + 0x38)

/* ================= SysTick ================= */

#define SYST_CSR        REG32(0xE000E010UL)
#define SYST_RVR        REG32(0xE000E014UL)
#define SYST_CVR        REG32(0xE000E018UL)

/* ================= NVIC ================= */

#define NVIC_ISER0      REG32(0xE000E100UL)
#define NVIC_ISER1      REG32(0xE000E104UL)

#endif /* CLOCKS_H_ */
