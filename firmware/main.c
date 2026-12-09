#include "stm32f4xx.h"

enum {
    HSI_HZ = 16000000u,
    TICKS_PER_SECOND = 1000u,
    LD2_PIN = 5u,
};

static volatile uint32_t blink_interval_ms = 500u;
static uint32_t elapsed_ms;

void SysTick_Handler(void)
{
    if (++elapsed_ms >= blink_interval_ms) {
        const uint32_t pin = 1u << LD2_PIN;
        GPIOA->BSRR = (GPIOA->ODR & pin) != 0u ? pin << 16u : pin;
        elapsed_ms = 0u;
    }
}

int main(void)
{
    const uint32_t mode_shift = LD2_PIN * 2u;
    const uint32_t pin = 1u << LD2_PIN;

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC->AHB1ENR;
    GPIOA->BSRR = pin << 16u;
    GPIOA->OTYPER &= ~pin;
    GPIOA->PUPDR &= ~(3u << mode_shift);
    GPIOA->MODER = (GPIOA->MODER & ~(3u << mode_shift)) | (1u << mode_shift);

    if (SysTick_Config(HSI_HZ / TICKS_PER_SECOND) != 0u) {
        for (;;) {
            __NOP();
        }
    }

    for (;;) {
        __WFI();
    }
}
