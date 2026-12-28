/* SPDX-License-Identifier: MIT */
#include "stm32f4/gpio.h"
#include "stm32f4xx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GPIO_TypeDef test_gpio[8];
RCC_TypeDef test_rcc;

#define CHECK(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void test_clock(void)
{
    const uint32_t other = UINT32_C(1) << 21;
    test_rcc.AHB1ENR = other;
    for (unsigned p = 0U; p < 8U; ++p) {
        const enum stm32f4_gpio_port port = (enum stm32f4_gpio_port)p;
        CHECK(!stm32f4_rcc_gpio_is_enabled(port));
        CHECK(stm32f4_rcc_gpio_enable(port));
        CHECK(stm32f4_rcc_gpio_enable(port));
        CHECK(test_rcc.AHB1ENR == (other | (UINT32_C(1) << p)));
        CHECK(stm32f4_rcc_gpio_is_enabled(port));
        CHECK(stm32f4_rcc_gpio_disable(port));
        CHECK(!stm32f4_rcc_gpio_is_enabled(port));
        CHECK(test_rcc.AHB1ENR == other);
    }
    CHECK(!stm32f4_rcc_gpio_enable((enum stm32f4_gpio_port)8));
    CHECK(!stm32f4_rcc_gpio_disable((enum stm32f4_gpio_port)-1));
    CHECK(!stm32f4_rcc_gpio_is_enabled((enum stm32f4_gpio_port)8));
    CHECK(test_rcc.AHB1ENR == other);
}

static uint32_t field(uint32_t old, uint32_t mask, uint32_t shift,
                      uint32_t value)
{
    return (old & ~(mask << shift)) | (value << shift);
}

static void test_configure(void)
{
    const uint32_t pattern = UINT32_C(0xa5a5a5a5);
    for (unsigned p = 0U; p < 8U; ++p) {
        const enum stm32f4_gpio_port port = (enum stm32f4_gpio_port)p;
        CHECK(stm32f4_rcc_gpio_enable(port));
        for (uint32_t pin = 0U; pin < 16U; ++pin) {
            for (unsigned mode = 0U; mode < 4U; ++mode) {
                const struct stm32f4_gpio_config config = {
                    .mode = (enum stm32f4_gpio_mode)mode,
                    .output_type = STM32F4_GPIO_OPEN_DRAIN,
                    .speed = STM32F4_GPIO_HIGH_SPEED,
                    .pull = STM32F4_GPIO_PULL_UP,
                    .alternate_function = 7U,
                    .initial_high = (pin % 2U) == 0U,
                };
                const GPIO_TypeDef original = {
                    .MODER = pattern, .OTYPER = pattern,
                    .OSPEEDR = pattern, .PUPDR = pattern,
                    .IDR = pattern, .ODR = pattern, .BSRR = pattern,
                    .LCKR = 0U, .AFR = {pattern, pattern}
                };
                test_gpio[p] = original;
                CHECK(stm32f4_gpio_configure(port, pin, &config));
                const GPIO_TypeDef result = test_gpio[p];
                CHECK(result.MODER == field(pattern, 3U, 2U * pin, mode));
                CHECK(result.OTYPER == field(pattern, 1U, pin, 1U));
                CHECK(result.OSPEEDR == field(pattern, 3U, 2U * pin, 2U));
                CHECK(result.PUPDR == field(pattern, 3U, 2U * pin, 1U));
                CHECK(result.IDR == pattern && result.ODR == pattern);
                CHECK(result.LCKR == 0U);
                if (mode == STM32F4_GPIO_ALTERNATE) {
                    CHECK(result.AFR[pin / 8U] ==
                          field(pattern, 15U, 4U * (pin % 8U), 7U));
                    CHECK(result.AFR[1U - pin / 8U] == pattern);
                } else {
                    CHECK(result.AFR[0] == pattern && result.AFR[1] == pattern);
                }
                if (mode == STM32F4_GPIO_OUTPUT) {
                    CHECK(result.BSRR == (UINT32_C(1) <<
                          (pin + (config.initial_high ? 0U : 16U))));
                } else {
                    CHECK(result.BSRR == pattern);
                }
            }
        }
        CHECK(stm32f4_rcc_gpio_disable(port));
    }
}

static void test_io(void)
{
    CHECK(stm32f4_rcc_gpio_enable(STM32F4_GPIO_C));
    for (uint32_t pin = 0U; pin < 16U; ++pin) {
        bool level = false;
        GPIOC->ODR = UINT32_C(0x5a5a);
        CHECK(stm32f4_gpio_write(STM32F4_GPIO_C, pin, true));
        CHECK(GPIOC->BSRR == (UINT32_C(1) << pin));
        CHECK(stm32f4_gpio_write(STM32F4_GPIO_C, pin, false));
        CHECK(GPIOC->BSRR == (UINT32_C(1) << (pin + 16U)));
        CHECK(GPIOC->ODR == UINT32_C(0x5a5a));
        GPIOC->IDR = UINT32_C(1) << pin;
        CHECK(stm32f4_gpio_read(STM32F4_GPIO_C, pin, &level) && level);
        GPIOC->IDR = ~(UINT32_C(1) << pin);
        CHECK(stm32f4_gpio_read(STM32F4_GPIO_C, pin, &level) && !level);
    }
    CHECK(stm32f4_rcc_gpio_disable(STM32F4_GPIO_C));
}

static void test_rejection(void)
{
    struct stm32f4_gpio_config config = {0};
    bool level = true;
    GPIO_TypeDef before[8];
    memcpy(before, test_gpio, sizeof before);
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, &config));
    CHECK(!stm32f4_gpio_write(STM32F4_GPIO_A, 0U, true));
    CHECK(!stm32f4_gpio_read(STM32F4_GPIO_A, 0U, &level) && level);
    CHECK(stm32f4_rcc_gpio_enable(STM32F4_GPIO_A));
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 16U, &config));
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, NULL));
    CHECK(!stm32f4_gpio_configure((enum stm32f4_gpio_port)8, 0U, &config));
    config.mode = (enum stm32f4_gpio_mode)-1;
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, &config));
    config.mode = STM32F4_GPIO_OUTPUT;
    config.output_type = (enum stm32f4_gpio_output_type)2;
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, &config));
    config.output_type = STM32F4_GPIO_PUSH_PULL;
    config.speed = (enum stm32f4_gpio_speed)4;
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, &config));
    config.speed = STM32F4_GPIO_LOW_SPEED;
    config.pull = (enum stm32f4_gpio_pull)3;
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, &config));
    config.pull = STM32F4_GPIO_NO_PULL;
    config.alternate_function = 16U;
    CHECK(!stm32f4_gpio_configure(STM32F4_GPIO_A, 0U, &config));
    CHECK(!stm32f4_gpio_write(STM32F4_GPIO_A, UINT32_MAX, true));
    CHECK(!stm32f4_gpio_write((enum stm32f4_gpio_port)-1, 0U, true));
    CHECK(!stm32f4_gpio_read(STM32F4_GPIO_A, 16U, &level) && level);
    CHECK(!stm32f4_gpio_read(STM32F4_GPIO_A, 0U, NULL));
    CHECK(!stm32f4_gpio_read((enum stm32f4_gpio_port)8, 0U, &level) && level);
    CHECK(memcmp(before, test_gpio, sizeof before) == 0);
    CHECK(stm32f4_rcc_gpio_disable(STM32F4_GPIO_A));
}

int main(void)
{
    test_clock();
    test_configure();
    test_io();
    test_rejection();
    puts("RCC/GPIO register tests passed.");
    return EXIT_SUCCESS;
}
