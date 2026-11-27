/*
 * irq.h: NVIC and interrupt masking (API given; you write irq.c).
 * NVIC = Nested Vectored Interrupt Controller (Armv8-M ARM / Cortex-M33 Generic User Guide).
 */
#ifndef IRQ_H
#define IRQ_H
#include <stdint.h>

/* RP2350 interrupt numbers (datasheet: "Interrupts" table). Check them yourself. */
#define IRQ_IO_BANK0  21u
#define IRQ_UART0     33u

void irq_enable(unsigned irq);                 /* NVIC_ISERn */
void irq_disable(unsigned irq);                /* NVIC_ICERn */
void irq_clear_pending(unsigned irq);          /* NVIC_ICPRn */
void irq_set_priority(unsigned irq, uint8_t prio);  /* NVIC_IPRn; 0 = most urgent. Only the top 4 bits exist. */

/* Critical sections that can nest:
 *     uint32_t s = irq_save();   ... no interrupts here ...   irq_restore(s);
 * irq_save returns the old PRIMASK and executes `cpsid i`.
 * irq_restore writes PRIMASK back (it does NOT blindly enable: why does that matter?) */
uint32_t irq_save(void);
void     irq_restore(uint32_t saved);

#endif
