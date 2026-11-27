/*
 * image_def.S: the RP2350 boot "IMAGE_DEF" block. (Given; read it.)
 *
 * The RP2350 boot ROM won't run whatever happens to be in flash. It searches
 * the first 4 KB of flash for a "block" that describes the image: its CPU
 * architecture, security mode, chip. No valid block means no boot, and the
 * Pico 2 just shows up as a USB drive again.
 *
 * Datasheet: "Bootrom" chapter → "Image definitions" and "Minimum viable
 * image metadata". The values below are explained there. Find them!
 *
 * Without a VECTOR_TABLE item, the boot ROM assumes the vector table is at
 * the start of the image (0x10000000): it reads the initial stack pointer and
 * reset handler from it. That's why linker.ld puts .vectors first.
 */
    .section .image_def, "a"
    .align 2
    .global __image_def
__image_def:
    .word 0xffffded3        /* PICOBIN_BLOCK_MARKER_START                        */
    .word 0x10210142        /* item: IMAGE_TYPE (0x42), size 1 word,
                             *   flags 0x1021 = EXE | SECURE | ARM | RP2350
                             *   decode these bits yourself (Question 5)          */
    .word 0x000001ff        /* item: LAST (0xff), total size of items = 1 word   */
    .word 0x00000000        /* link to next block: 0 = points to itself, a loop of one */
    .word 0xab123579        /* PICOBIN_BLOCK_MARKER_END                          */
