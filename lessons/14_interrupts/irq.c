#include "irq.h"
#include "rp2350.h"

/* TODO(1): NVIC register addresses (PPB, 0xE000E000 region):
 *   ISER0 (set-enable), ICER0 (clear-enable), ICPR0 (clear-pending), IPR0 (priority, 1 byte per IRQ).
 * Each ISER/ICER/ICPR register covers 32 IRQs: IRQ 33 is bit 1 of the SECOND register. */

void irq_enable(unsigned irq)        { (void)irq; /* TODO(2) */ }
void irq_disable(unsigned irq)       { (void)irq; /* TODO(2) */ }
void irq_clear_pending(unsigned irq) { (void)irq; /* TODO(2) */ }

void irq_set_priority(unsigned irq, uint8_t prio)
{
    /* TODO(2): IPR is byte-addressable. The RP2350 implements only the top 4 bits of each byte. */
    (void)irq; (void)prio;
}

uint32_t irq_save(void)
{
    /* TODO(3): inline asm: read PRIMASK (mrs), then cpsid i. Add a "memory" clobber. Why? */
    return 0;
}

void irq_restore(uint32_t saved)
{
    /* TODO(3): msr primask, saved */
    (void)saved;
}
