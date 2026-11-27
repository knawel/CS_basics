/* Three "delay loops". Compile with -O2 and read the assembly. */
#include <stdint.h>

void delay_plain(uint32_t n)
{
    for (uint32_t i = 0; i < n; i++) {
    }
}

void delay_volatile(uint32_t n)
{
    for (volatile uint32_t i = 0; i < n; i++) {
    }
}

void delay_nop(uint32_t n)
{
    for (uint32_t i = 0; i < n; i++)
        __asm__ volatile("nop");
}

/* A fake hardware status register. What does the loop compile to with and
 * without volatile? This is the #1 bare-metal bug. */
uint32_t        fake_status;
volatile uint32_t fake_status_v;

void wait_ready(void)   { while ((fake_status & 1u) == 0) { } }
void wait_ready_v(void) { while ((fake_status_v & 1u) == 0) { } }
