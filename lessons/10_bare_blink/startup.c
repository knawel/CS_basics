/*
 * startup.c: what runs BEFORE main().
 *
 * On your laptop, the OS loader and crt0 do all of this for you. Here nobody
 * does it: after the boot ROM jumps to Reset_Handler, RAM contains garbage.
 */
#include <stdint.h>

/* Symbols defined in linker.ld. They have no storage. Only their ADDRESS
 * means something: &__data_start__ is the address where .data begins. */
extern uint32_t __stack_top;
extern uint32_t __data_start__, __data_end__, __data_load__;
extern uint32_t __bss_start__, __bss_end__;

int main(void);

void Reset_Handler(void)
{
    /* TODO(5): copy .data from flash (__data_load__) to RAM (__data_start__ .. __data_end__) */

    /* TODO(6): fill .bss (__bss_start__ .. __bss_end__) with zeros */

    main();

    for (;;) {   /* main() should never return. If it does, park here. */
    }
}

/* Any exception without its own handler ends up here. An infinite loop is
 * easy to spot in a debugger (lesson 12): "why is the PC sitting in Default_Handler?" */
void Default_Handler(void)
{
    for (;;) {
    }
}

/* "weak" means: use this unless another file defines a function with the same
 * name. In lesson 14 you'll write SysTick_Handler in main.c and it simply
 * replaces this alias, with no edits to startup.c. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
/* TODO(7): add weak aliases for the other Cortex-M33 exceptions you put in the table below. */

typedef void (*vector_t)(void);

/*
 * The vector table: an array of addresses, read by the CPU HARDWARE.
 * Entry 0 is the initial stack pointer (not a function!), entry 1 is the reset handler.
 * Find the table in the Armv8-M ARM or the Cortex-M33 Generic User Guide
 * ("Vector table").
 */
__attribute__((section(".vectors"), used))
const vector_t vector_table[16] = {
    (vector_t)&__stack_top,     /* 0: initial SP */
    Reset_Handler,              /* 1: Reset */
    NMI_Handler,                /* 2: NMI */
    HardFault_Handler,          /* 3: HardFault */
    /* TODO(7): entries 4..15. Reserved entries are 0. */
};
