/* SPDX-License-Identifier: MIT */
#ifndef NUCLEO_F446RE_BOARD_H
#define NUCLEO_F446RE_BOARD_H

#include "stm32f4/rcc.h"

/* UM1724: LD2 connects to Arduino D13 / PA5, active high. */
#define BOARD_LD2_PORT STM32F4_GPIO_A
#define BOARD_LD2_PIN 5U

#endif
