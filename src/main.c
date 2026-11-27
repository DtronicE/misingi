#include "gpio.h"

#define ONBOARD_LED_PIN 25U

/* Simple blocking delay using CPU NOP instructions */
static void delay(volatile uint32_t count) {
    while (count > 0U) {
        __asm volatile ("nop");
        count--;
    }
}

int main(void) {
    /* Initialize GPIO 25 (onboard LED on Raspberry Pi Pico) as an output */
    gpio_init_output(ONBOARD_LED_PIN);

    /* Infinite superloop: toggle the LED continuously */
    while (1) {
        gpio_toggle(ONBOARD_LED_PIN);
        delay(500000U);
    }

    return 0;
}