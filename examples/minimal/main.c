/* SPDX-License-Identifier: MIT */
#include "board.h"
#include "stm32f4/gpio.h"
#include "stm32f4/startup_status.h"
#include "stm32f4xx.h"

int main(void)
{
    stm32f4_check_startup();

    /* Solid LD2 indicates that startup passed and GPIO initialization ran. */
    const struct stm32f4_gpio_config led_config = {
        .mode = STM32F4_GPIO_OUTPUT,
        .output_type = STM32F4_GPIO_PUSH_PULL,
        .speed = STM32F4_GPIO_LOW_SPEED,
        .pull = STM32F4_GPIO_NO_PULL,
        .initial_high = stm32f4_startup_status == STM32F4_STARTUP_READY,
    };

    if (stm32f4_rcc_gpio_enable(BOARD_LD2_PORT)) {
        (void)stm32f4_gpio_configure(BOARD_LD2_PORT, BOARD_LD2_PIN, &led_config);
    }

    for (;;) {
        __WFI();
    }
}
