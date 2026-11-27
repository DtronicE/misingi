/* RP2040 Memory Map (Source: RP2040 Datasheet Chapter 2.2) */
MEMORY
{
    FLASH(rx) : ORIGIN = 0x10000000, LENGTH = 2048k
    RAM(rwx)  : ORIGIN = 0x20000000, LENGTH = 256k
}

ENTRY(Reset_Handler)

SECTIONS
{
    /* Vector table and executable code go into Flash */
    .text :
    {
        KEEP(*(.vectors))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* Initialized global/static variables (stored in Flash, copied to RAM at boot) */
    .data : AT(_etext)
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM

    /* Uninitialized global/static variables (zeroed out in RAM at boot) */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Top of the stack sits at the very end of the 256 KB RAM bank */
    _estack = ORIGIN(RAM) + LENGTH(RAM);
}