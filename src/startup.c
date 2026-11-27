#include <stdint.h>

/* Symbols defined in linker/memmap.ld */
extern uint32_t _estack;
extern uint32_t _etext;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Entry point of our application (we will create this in src/main.c next) */
int main(void);

/* Default handler for unexpected interrupts */
void Default_Handler(void) {
    while (1) {
        /* Trap CPU safely */
    }
}

/* First function executed by the CPU after reset */
void Reset_Handler(void) {
    /* 1. Copy initialized data (.data) from Flash to SRAM */
    uint32_t *src = &_etext;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 2. Zero-fill uninitialized data (.bss) in SRAM */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    /* 3. Jump to user application */
    main();

    /* 4. If main() ever returns, trap CPU safely */
    while (1) {}
}

/* ARM Cortex-M0+ Vector Table (placed at 0x10000000 via .vectors section) */
__attribute__((section(".vectors"), used))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,         /* 0: Initial Stack Pointer */
    (uint32_t)Reset_Handler,    /* 1: Reset Handler */
    (uint32_t)Default_Handler,  /* 2: NMI Handler */
    (uint32_t)Default_Handler,  /* 3: HardFault Handler */
};