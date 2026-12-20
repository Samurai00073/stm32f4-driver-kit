/* SPDX-License-Identifier: MIT */
#ifndef STM32F4_RCC_H
#define STM32F4_RCC_H

#include <stdbool.h>

enum stm32f4_gpio_port {
    STM32F4_GPIO_A = 0,
    STM32F4_GPIO_B,
    STM32F4_GPIO_C,
    STM32F4_GPIO_D,
    STM32F4_GPIO_E,
    STM32F4_GPIO_F,
    STM32F4_GPIO_G,
    STM32F4_GPIO_H,
};

/* Clock gating only: no change to system clock or bus prescalers.
 * Serialize gating/configuration with other users of the port and RCC. */
bool stm32f4_rcc_gpio_enable(enum stm32f4_gpio_port port);
bool stm32f4_rcc_gpio_disable(enum stm32f4_gpio_port port);
bool stm32f4_rcc_gpio_is_enabled(enum stm32f4_gpio_port port);

#endif
