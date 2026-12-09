/* SPDX-License-Identifier: MIT */
#include "stm32f4/startup_status.h"
#include "stm32f4xx.h"

int main(void)
{
    stm32f4_check_startup();

    for (;;) {
        __WFI();
    }
}
