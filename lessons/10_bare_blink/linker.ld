/*
 * linker.ld: tells the linker WHERE everything goes in the RP2350's memory.
 * Fill in the TODOs. Datasheet: "Address map" (flash = XIP, SRAM).
 */

ENTRY(Reset_Handler)   /* for the debugger/ELF header; the boot ROM uses the vector table */

MEMORY
{
    /* TODO(1): FLASH starts at the XIP base address. The Pico 2 has 4 MB.
     *          RAM: use the main 512 KB SRAM (SRAM0-7) and ignore SRAM8/9 for now. */
    FLASH (rx)  : ORIGIN = 0x0 /* TODO */, LENGTH = 0 /* TODO */
    RAM   (rwx) : ORIGIN = 0x0 /* TODO */, LENGTH = 0 /* TODO */
}

/* The stack starts at the END of RAM and grows down. */
__stack_top = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .text :
    {
        KEEP(*(.vectors))      /* MUST be first: the boot ROM reads it at the start of flash */
        KEEP(*(.image_def))    /* must be within the first 4 KB */
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /*
     * .data: variables with initial values. They must LIVE in RAM (VMA) but
     * their initial values are STORED in flash (LMA). startup.c copies them.
     *
     * TODO(2): complete this section:
     *   - define __data_start__ at the beginning and __data_end__ at the end
     *   - collect *(.data*)
     *   - place it in RAM, but load it into FLASH:   > RAM AT > FLASH
     */
    .data :
    {
        /* TODO */
    }

    /* TODO(3): define __data_load__ as the flash (load) address of .data.  Hint: LOADADDR() */

    /*
     * .bss: zero-initialised variables. NOLOAD: nothing is stored in flash.
     * TODO(4): __bss_start__ / __bss_end__ around *(.bss*) and *(COMMON); place in RAM.
     */
    .bss (NOLOAD) :
    {
        /* TODO */
    }

    /* Catch mistakes at link time instead of at run time: */
    ASSERT(__image_def - ORIGIN(FLASH) < 4K, "IMAGE_DEF must be in the first 4 KB of flash")
}
