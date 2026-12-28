/* SPDX-License-Identifier: MIT */
/* Host-only test double. Not a peripheral simulator or production header. */
#ifndef HOST_STM32F4XX_H
#define HOST_STM32F4XX_H
#include <stdint.h>

typedef struct {
    volatile uint32_t MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR;
    volatile uint32_t AFR[2];
} GPIO_TypeDef;
typedef struct {
    volatile uint32_t AHB1ENR;
} RCC_TypeDef;

extern GPIO_TypeDef test_gpio[8];
extern RCC_TypeDef test_rcc;
#define RCC (&test_rcc)
#define GPIOA (&test_gpio[0])
#define GPIOB (&test_gpio[1])
#define GPIOC (&test_gpio[2])
#define GPIOD (&test_gpio[3])
#define GPIOE (&test_gpio[4])
#define GPIOF (&test_gpio[5])
#define GPIOG (&test_gpio[6])
#define GPIOH (&test_gpio[7])
#define RCC_AHB1ENR_GPIOAEN (UINT32_C(1) << 0)
#define RCC_AHB1ENR_GPIOBEN (UINT32_C(1) << 1)
#define RCC_AHB1ENR_GPIOCEN (UINT32_C(1) << 2)
#define RCC_AHB1ENR_GPIODEN (UINT32_C(1) << 3)
#define RCC_AHB1ENR_GPIOEEN (UINT32_C(1) << 4)
#define RCC_AHB1ENR_GPIOFEN (UINT32_C(1) << 5)
#define RCC_AHB1ENR_GPIOGEN (UINT32_C(1) << 6)
#define RCC_AHB1ENR_GPIOHEN (UINT32_C(1) << 7)
#endif
