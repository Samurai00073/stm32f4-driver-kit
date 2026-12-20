/* SPDX-License-Identifier: MIT */
#include "stm32f4/gpio.h"
#include "stm32f4xx.h"
#include <stddef.h>

static GPIO_TypeDef *gpio_registers(enum stm32f4_gpio_port port)
{
    switch (port) {
    case STM32F4_GPIO_A: return GPIOA;
    case STM32F4_GPIO_B: return GPIOB;
    case STM32F4_GPIO_C: return GPIOC;
    case STM32F4_GPIO_D: return GPIOD;
    case STM32F4_GPIO_E: return GPIOE;
    case STM32F4_GPIO_F: return GPIOF;
    case STM32F4_GPIO_G: return GPIOG;
    case STM32F4_GPIO_H: return GPIOH;
    default: return NULL;
    }
}

static bool config_valid(const struct stm32f4_gpio_config *config)
{
    return config != NULL &&
           (unsigned int)config->mode <= STM32F4_GPIO_ANALOG &&
           (unsigned int)config->output_type <= STM32F4_GPIO_OPEN_DRAIN &&
           (unsigned int)config->speed <= STM32F4_GPIO_VERY_HIGH_SPEED &&
           (unsigned int)config->pull <= STM32F4_GPIO_PULL_DOWN &&
           config->alternate_function <= 15U;
}

static void update_field(volatile uint32_t *reg, uint32_t mask,
                         uint32_t shift, uint32_t value)
{
    *reg = (*reg & ~(mask << shift)) | (value << shift);
}

bool stm32f4_gpio_configure(enum stm32f4_gpio_port port, uint32_t pin,
                          const struct stm32f4_gpio_config *config)
{
    GPIO_TypeDef *const gpio = gpio_registers(port);
    if (gpio == NULL || pin >= 16U || !config_valid(config) ||
        !stm32f4_rcc_gpio_is_enabled(port)) {
        return false;
    }

    const uint32_t shift = 2U * pin;
    update_field(&gpio->OTYPER, 1U, pin, (uint32_t)config->output_type);
    update_field(&gpio->OSPEEDR, 3U, shift, (uint32_t)config->speed);
    update_field(&gpio->PUPDR, 3U, shift, (uint32_t)config->pull);

    if (config->mode == STM32F4_GPIO_ALTERNATE) {
        update_field(&gpio->AFR[pin / 8U], 15U, 4U * (pin % 8U),
                     config->alternate_function);
    } else if (config->mode == STM32F4_GPIO_OUTPUT) {
        /* Preload the output latch before switching the pin to output mode. */
        gpio->BSRR = UINT32_C(1) << (pin + (config->initial_high ? 0U : 16U));
    }

    /* Select the mode last, after the electrical settings and latch. */
    update_field(&gpio->MODER, 3U, shift, (uint32_t)config->mode);
    return true;
}

bool stm32f4_gpio_write(enum stm32f4_gpio_port port, uint32_t pin, bool high)
{
    GPIO_TypeDef *const gpio = gpio_registers(port);
    if (gpio == NULL || pin >= 16U || !stm32f4_rcc_gpio_is_enabled(port)) {
        return false;
    }
    gpio->BSRR = UINT32_C(1) << (pin + (high ? 0U : 16U));
    return true;
}

bool stm32f4_gpio_read(enum stm32f4_gpio_port port, uint32_t pin, bool *high)
{
    GPIO_TypeDef *const gpio = gpio_registers(port);
    if (gpio == NULL || pin >= 16U || high == NULL ||
        !stm32f4_rcc_gpio_is_enabled(port)) {
        return false;
    }
    *high = (gpio->IDR & (UINT32_C(1) << pin)) != 0U;
    return true;
}
