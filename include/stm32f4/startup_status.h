/* SPDX-License-Identifier: MIT */
#ifndef STM32F4_STARTUP_STATUS_H
#define STM32F4_STARTUP_STATUS_H

#include <stdint.h>

enum stm32f4_startup_state {
    STM32F4_STARTUP_PENDING = 0,
    STM32F4_STARTUP_READY = 1,
    STM32F4_STARTUP_DATA_FAILURE = 2,
    STM32F4_STARTUP_BSS_FAILURE = 3,
};

/* A 32-bit debugger watch symbol. The check must run once per hardware reset. */
extern volatile uint32_t stm32f4_startup_status;

void stm32f4_check_startup(void);

#endif
