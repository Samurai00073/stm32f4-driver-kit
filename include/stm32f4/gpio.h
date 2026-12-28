/* SPDX-License-Identifier: MIT */
#ifndef STM32F4_GPIO_DRIVER_H
#define STM32F4_GPIO_DRIVER_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4/rcc.h"

enum stm32f4_gpio_mode {
    STM32F4_GPIO_INPUT = 0,
    STM32F4_GPIO_OUTPUT,
    STM32F4_GPIO_ALTERNATE,
    STM32F4_GPIO_ANALOG,
};

enum stm32f4_gpio_output_type {
    STM32F4_GPIO_PUSH_PULL = 0,
    STM32F4_GPIO_OPEN_DRAIN,
};

enum stm32f4_gpio_speed {
    STM32F4_GPIO_LOW_SPEED = 0,
    STM32F4_GPIO_MEDIUM_SPEED,
    STM32F4_GPIO_HIGH_SPEED,
    STM32F4_GPIO_VERY_HIGH_SPEED,
};

enum stm32f4_gpio_pull {
    STM32F4_GPIO_NO_PULL = 0,
    STM32F4_GPIO_PULL_UP,
    STM32F4_GPIO_PULL_DOWN,
};

struct stm32f4_gpio_config {
    enum stm32f4_gpio_mode mode;
    enum stm32f4_gpio_output_type output_type;
    enum stm32f4_gpio_speed speed;
    enum stm32f4_gpio_pull pull;
    uint32_t alternate_function;  /* 0..15; used only in alternate mode. */
    bool initial_high;            /* Used only in output mode. */
};

/* Enable the port clock before any call. These functions validate register
 * fields, not package bond-out, board wiring or alternate signal mapping.
 * Configure only unlocked pins; serialize configuration and clock gating.
 * Invalid arguments or a disabled port return false without GPIO writes. */
bool stm32f4_gpio_configure(enum stm32f4_gpio_port port, uint32_t pin,
                          const struct stm32f4_gpio_config *config);
/* Write output latch using one BSRR store; configure output mode to drive. */
bool stm32f4_gpio_write(enum stm32f4_gpio_port port, uint32_t pin, bool high);
/* Read pin input level (IDR); false return leaves *high unchanged. */
bool stm32f4_gpio_read(enum stm32f4_gpio_port port, uint32_t pin, bool *high);

#endif
