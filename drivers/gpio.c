#include "gpio.h"

void gpio_init_output(uint8_t pin) {
    /* 1. Release IO_BANK0 from reset (RP2040 Datasheet Chapter 2.14.3) */
    RESETS_RESET &= ~RESETS_IO_BANK0_BIT;
    while ((RESETS_RESET_DONE & RESETS_IO_BANK0_BIT) == 0U) {
        /* Wait until IO_BANK0 peripheral is ready */
    }

    /* 2. Set pin function select (bits 4:0) to SIO (5) (Chapter 2.19.6) */
    uint32_t ctrl = GPIO_CTRL(pin);
    ctrl &= ~0x1fU;
    ctrl |= GPIO_FUNC_SIO;
    GPIO_CTRL(pin) = ctrl;

    /* 3. Enable output driver for this pin in SIO (Chapter 2.3.1.7) */
    SIO_GPIO_OE_SET = (1U << pin);
}

void gpio_set(uint8_t pin) {
    SIO_GPIO_OUT_SET = (1U << pin);
}

void gpio_clear(uint8_t pin) {
    SIO_GPIO_OUT_CLR = (1U << pin);
}

void gpio_toggle(uint8_t pin) {
    SIO_GPIO_OUT_XOR = (1U << pin);
}