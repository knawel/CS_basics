/*
 * fault.S: the HardFault entry point, in assembly. (Given: a preview of lesson 12.)
 *
 * When an exception happens, the CPU automatically pushes 8 registers onto the
 * stack that was active at the time:   r0 r1 r2 r3 r12 lr pc xpsr
 * Then it puts a magic EXC_RETURN value into lr. Bit 2 of that value tells us
 * WHICH stack was in use: 0 = MSP (main stack), 1 = PSP (process stack, used by an RTOS).
 *
 * We find that stack and pass a pointer to the 8 saved words to C.
 * This can't be written in C: the C compiler would push its own stuff first.
 */
    .syntax unified
    .cpu cortex-m33
    .thumb

    .section .text.HardFault_Handler, "ax"
    .global HardFault_Handler          /* overrides the weak alias in startup.c */
    .type   HardFault_Handler, %function
HardFault_Handler:
    tst     lr, #4                     /* test bit 2 of EXC_RETURN          */
    ite     eq                         /* If-Then-Else block for the next 2 */
    mrseq   r0, msp                    /*   bit 2 == 0 → r0 = MSP           */
    mrsne   r0, psp                    /*   bit 2 == 1 → r0 = PSP           */
    b       hardfault_c                /* tail call: hardfault_c(r0)        */
    .size HardFault_Handler, . - HardFault_Handler
