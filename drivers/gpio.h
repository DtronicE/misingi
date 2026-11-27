#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/* ============================================================================
 * RP2040 Peripheral Base Addresses (Source: RP2040 Datasheet Chapter 2.2)
 * ============================================================================ */
#define RESETS_BASE     0x4000c000U
#define IO_BANK0_BASE   0x40014000U
#define SIO_BASE        0xd0000000U

/* ============================================================================
 * Subsystem Resets Registers (Source: RP2040 Datasheet Chapter 2.14.3)
 * ============================================================================ */
#define RESETS_RESET        (*(volatile uint32_t *)(RESETS_BASE + 0x00U))
#define RESETS_RESET_DONE   (*(volatile uint32_t *)(RESETS_BASE + 0x08U))
#define RESETS_IO_BANK0_BIT (1U << 5)

/* ============================================================================
 * IO_BANK0 Registers (Source: RP2040 Datasheet Chapter 2.19.6)
 * Each GPIO has a STATUS (+0x00) and CTRL (+0x04) register (8 bytes per pin)
 * ============================================================================ */
#define GPIO_CTRL(pin)      (*(volatile uint32_t *)(IO_BANK0_BASE + 0x04U + ((pin) * 8U)))
#define GPIO_FUNC_SIO       5U

/* ============================================================================
 * Single-Cycle IO (SIO) Registers (Source: RP2040 Datasheet Chapter 2.3.1.7)
 * ============================================================================ */
#define SIO_GPIO_OUT_SET    (*(volatile uint32_t *)(SIO_BASE + 0x014U))
#define SIO_GPIO_OUT_CLR    (*(volatile uint32_t *)(SIO_BASE + 0x018U))
#define SIO_GPIO_OUT_XOR    (*(volatile uint32_t *)(SIO_BASE + 0x01cU))
#define SIO_GPIO_OE_SET     (*(volatile uint32_t *)(SIO_BASE + 0x024U))

/* ============================================================================
 * Public Driver API
 * ============================================================================ */
void gpio_init_output(uint8_t pin);
void gpio_set(uint8_t pin);
void gpio_clear(uint8_t pin);
void gpio_toggle(uint8_t pin);

#endif /* GPIO_H */