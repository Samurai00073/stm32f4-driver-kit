/* SPDX-License-Identifier: MIT */
#include "stm32f4/startup_status.h"

#define STARTUP_DATA_COOKIE UINT32_C(0x46344652)

/* A volatile SRAM read prevents folding the initialized-data check. */
static volatile uint32_t startup_data_cookie = STARTUP_DATA_COOKIE;
volatile uint32_t stm32f4_startup_status;

void stm32f4_check_startup(void)
{
    if (startup_data_cookie != STARTUP_DATA_COOKIE) {
        stm32f4_startup_status = STM32F4_STARTUP_DATA_FAILURE;
    } else if (stm32f4_startup_status != STM32F4_STARTUP_PENDING) {
        stm32f4_startup_status = STM32F4_STARTUP_BSS_FAILURE;
    } else {
        stm32f4_startup_status = STM32F4_STARTUP_READY;
    }
}
