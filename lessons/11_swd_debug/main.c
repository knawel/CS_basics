/*
 * main.c: a program that crashes in six different ways. Your job is to
 * diagnose each crash with the debugger, as if you didn't know the cause.
 *
 * `fault_kind` selects the crash. Change it FROM GDB, without recompiling:
 *     (gdb) break main
 *     (gdb) continue
 *     (gdb) set var fault_kind = 3
 *     (gdb) continue
 */
#include <stdint.h>
#include "gpio.h"
#include "rp2350.h"

volatile uint32_t fault_kind = 0;        /* 0 = no fault, just blink */
volatile uint32_t blink_count;

/* System Control Block registers (Armv8-M ARM / Cortex-M33 Generic User Guide, "System control block") */
#define SCB_CCR    0xE000ED14u           /* configuration and control */
#define SCB_SHCSR  0xE000ED24u           /* system handler control and state */
#define SCB_CFSR   0xE000ED28u           /* configurable fault status */
#define SCB_HFSR   0xE000ED2Cu           /* HardFault status */
#define SCB_BFAR   0xE000ED38u           /* BusFault address */

/* Everything the fault handler finds goes here, so the debugger can show it. */
typedef struct {
    uint32_t r0, r1, r2, r3, r12, lr, pc, xpsr;   /* the stacked frame */
    uint32_t cfsr, hfsr, bfar;
    const char *reason;                            /* filled in by you: TODO(2) */
} fault_info_t;

volatile fault_info_t fault_info;

/* Called from fault.S with a pointer to the 8 stacked words. */
void hardfault_c(const uint32_t *frame)
{
    /* TODO(1): copy the 8 stacked words into fault_info, and read CFSR, HFSR, BFAR. */
    (void)frame;

    /* TODO(2): decode CFSR into a human-readable fault_info.reason.
     * CFSR = UFSR (bits 31:16) | BFSR (15:8) | MMFSR (7:0). Find the bit meanings
     * in the Cortex-M33 Generic User Guide ("Configurable Fault Status Register").
     * At least: UNDEFINSTR, INVSTATE, UNALIGNED, DIVBYZERO, PRECISERR, IMPRECISERR. */
    fault_info.reason = "unknown";

    __asm__ volatile("bkpt #0");          /* stop here if a debugger is attached */
    for (;;) {                            /* no debugger: blink fast forever */
        gpio_toggle(LED_PIN);
        for (volatile uint32_t i = 0; i < 30000u; i++) {
        }
    }
}

/* ------------------------------------------------------------ the crashes */

typedef void (*fn_t)(void);

static void crash(uint32_t kind)
{
    switch (kind) {
    case 1: {                             /* write to the boot ROM at address 0 */
        *(volatile uint32_t *)0x00000000u = 0xDEAD;
        break;
    }
    case 2: {                             /* jump to an address with bit 0 clear */
        fn_t f = (fn_t)0x10000100u;
        f();
        break;
    }
    case 3: {                             /* divide by zero, with trapping enabled */
        REG(SCB_CCR) |= (1u << 4);        /* DIV_0_TRP */
        volatile uint32_t zero = 0;
        volatile uint32_t r = 100u / zero;
        (void)r;
        break;
    }
    case 4: {                             /* unaligned 64-bit load (LDRD always needs alignment) */
        volatile uint64_t *p = (volatile uint64_t *)0x20001001u;
        volatile uint64_t v = *p;
        (void)v;
        break;
    }
    case 5:                               /* an undefined instruction */
        __asm__ volatile(".short 0xde00"); /* UDF #0 */
        break;
    case 6: {                             /* read from a hole in the address map */
        volatile uint32_t v = *(volatile uint32_t *)0x30000000u;
        (void)v;
        break;
    }
    default:
        break;
    }
}

int main(void)
{
    gpio_init();
    gpio_init_output(LED_PIN);

    for (;;) {
        crash(fault_kind);
        gpio_toggle(LED_PIN);
        blink_count++;
        for (volatile uint32_t i = 0; i < 400000u; i++) {
        }
    }
}
