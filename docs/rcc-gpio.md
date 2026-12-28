# RCC and GPIO drivers

These freestanding C11 drivers use the pinned STM32F446 CMSIS device header
for register access, not STM32 HAL. Application headers expose only C types
and an enum for the port, not CMSIS register pointers.

## Scope and constraints

- RCC enables, disables and queries individual GPIO clocks on AHB1.
  It does not alter the system clock, PLL or bus prescalers. Reset clock
  configuration is retained. Read-back after enabling addresses the
  peripheral-clock enable delay described in ES0298.
- GPIO configures one pin at a time for input, output, alternate function or
  analog mode, with output type, speed, pull resistor and AF selection.
- GPIO writes the output latch through BSRR, without a read-modify-write
  of ODR. Reading uses IDR.
- Pins are numbered 0..15. The driver checks register encodings, not
  package pin availability, alternate-signal mapping, solder bridges or
  electrical limits. Consult the STM32F446xC/E data sheet and board manual.
  Some GPIO ports or pins are not bonded out on the 64-pin target.
- Drivers assume a single owner serializes register configuration and
  clock gating, and assume configuration is unlocked. Do not disable a
  port clock while another user needs it. GPIO configuration uses
  read-modify-write operations; these are not atomic. The BSRR store alone
  provides atomic latch set/reset of an individual bit.
- Output mode preloads the output latch before changing MODER. This helps
  avoid unintended initial levels when enabling an output, but does not
  guarantee glitch-free reconfiguration of a live alternate/output pin.
- No interrupts, EXTI configuration, toggle API, delays or system clock
  configuration are part of this milestone.

## Example

```c
#include "stm32f4/gpio.h"

const struct stm32f4_gpio_config led = {
    .mode = STM32F4_GPIO_OUTPUT,
    .output_type = STM32F4_GPIO_PUSH_PULL,
    .speed = STM32F4_GPIO_LOW_SPEED,
    .pull = STM32F4_GPIO_NO_PULL,
    .initial_high = false,
};

if (stm32f4_rcc_gpio_enable(STM32F4_GPIO_A) &&
    stm32f4_gpio_configure(STM32F4_GPIO_A, 5U, &led)) {
    (void)stm32f4_gpio_write(STM32F4_GPIO_A, 5U, true);
}
```

## Register references

- RM0390 Rev 9, section 6.3.10: RCC_AHB1ENR, offset 0x30,
  GPIO clock enables in bits 0..7.
- RM0390 Rev 9, section 7.4: GPIO MODER (0x00), OTYPER (0x04),
  OSPEEDR (0x08), PUPDR (0x0C), IDR (0x10), BSRR (0x18),
  AFRL (0x20), AFRH (0x24). Alternate functions use four bits per pin.
- ES0298 Rev 8, section 2.2.7: peripheral clock-enable delay and read-back.
- UM1724: onboard LD2 is active high; on the NUCLEO-F446RE it is PA5
  (Arduino D13).

Official references: [RM0390](https://www.st.com/resource/en/reference_manual/DM00135183.pdf),
[DS10693](https://www.st.com/resource/en/datasheet/stm32f446re.pdf),
[ES0298](https://www.st.com/resource/en/errata_sheet/dm00155929-stm32f446xcxe-device-errata-stmicroelectronics.pdf),
[UM1724](https://www.st.com/resource/en/user_manual/dm00105823.pdf).

## Verification

The firmware CTest checks the linked image and startup layout.
The native register tests verify all eight GPIO port mappings, all 16 pin
indices and four GPIO modes, AF register boundaries, clock-bit preservation,
BSRR masks, IDR reads and rejected inputs. The test double does not simulate
hardware timing, electrical behavior or the BSRR-to-ODR side effect.
Use the [board bring-up procedure](../boards/nucleo-f446re/README.md) for
physical validation; no physical results are claimed by the test suite.
