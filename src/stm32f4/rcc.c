/* SPDX-License-Identifier: MIT */
#include "stm32f4/rcc.h"
#include "stm32f4xx.h"

static uint32_t gpio_clock_mask(enum stm32f4_gpio_port port)
{
    switch (port) {
    case STM32F4_GPIO_A: return RCC_AHB1ENR_GPIOAEN;
    case STM32F4_GPIO_B: return RCC_AHB1ENR_GPIOBEN;
    case STM32F4_GPIO_C: return RCC_AHB1ENR_GPIOCEN;
    case STM32F4_GPIO_D: return RCC_AHB1ENR_GPIODEN;
    case STM32F4_GPIO_E: return RCC_AHB1ENR_GPIOEEN;
    case STM32F4_GPIO_F: return RCC_AHB1ENR_GPIOFEN;
    case STM32F4_GPIO_G: return RCC_AHB1ENR_GPIOGEN;
    case STM32F4_GPIO_H: return RCC_AHB1ENR_GPIOHEN;
    default: return 0U;
    }
}

bool stm32f4_rcc_gpio_enable(enum stm32f4_gpio_port port)
{
    const uint32_t mask = gpio_clock_mask(port);
    if (mask == 0U) {
        return false;
    }
    RCC->AHB1ENR |= mask;
    /* ES0298: read back after enabling so the AHB clock can settle. */
    (void)RCC->AHB1ENR;
    return true;
}

bool stm32f4_rcc_gpio_disable(enum stm32f4_gpio_port port)
{
    const uint32_t mask = gpio_clock_mask(port);
    if (mask == 0U) {
        return false;
    }
    RCC->AHB1ENR &= ~mask;
    return true;
}

bool stm32f4_rcc_gpio_is_enabled(enum stm32f4_gpio_port port)
{
    const uint32_t mask = gpio_clock_mask(port);
    return mask != 0U && (RCC->AHB1ENR & mask) != 0U;
}
