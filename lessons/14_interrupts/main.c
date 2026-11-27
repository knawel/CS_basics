/*
 * main.c: lesson 14, interrupts.
 *
 * Parts:
 *   A. SysTick: a 1 ms "heartbeat" interrupt → millis()
 *   B. UART RX interrupt → your lesson-05 ring buffer → a tiny command shell
 *   C. a button on GPIO 15 (to GND) → GPIO interrupt with debouncing
 *   D. a race condition you can measure, then fix
 */
#include <stdbool.h>
#include <stdint.h>
#include "clocks.h"
#include "gpio.h"
#include "irq.h"
#include "print.h"
#include "rp2350.h"
#include "ringbuf.h"
#include "uart.h"

#define BUTTON_PIN 15u

/* ======================================================= A. SysTick ===== */
/* SysTick is part of the Cortex-M33 core, not an RP2350 peripheral.
 * Registers: SYST_CSR 0xE000E010, SYST_RVR 0xE000E014, SYST_CVR 0xE000E018 */

static volatile uint32_t ms_ticks;

uint32_t millis(void) { return ms_ticks; }

static void systick_init_1ms(void)
{
    /* TODO(4): reload value for 1 ms at clocks_sys_hz(); clear CVR; CSR = CLKSOURCE | TICKINT | ENABLE */
}

/* The name matches the weak alias in startup.c, so this definition replaces it. */
void SysTick_Handler(void)
{
    ms_ticks++;
    /* part D: see below */
    extern void race_tick(void);
    race_tick();
}

/* ============================================ B. UART RX → ring buffer ===== */

static uint8_t rx_storage[64];
static ringbuf_t rx_rb;
static volatile uint32_t rx_dropped;

/* TODO(5): add this to your vector table in ../common/rp2350/startup.c at entry 16 + 33
 * (a weak alias, like the others). The table now needs 16 + 52 entries. */
void UART0_IRQHandler(void)
{
    /* TODO(6): while the RX FIFO is not empty: read UARTDR, rb_put it; count drops.
     * Reading DR clears the RX interrupt. Why must you drain the FIFO in a LOOP? */
}

static void uart_rx_irq_init(void)
{
    rb_init(&rx_rb, rx_storage, sizeof rx_storage);
    /* TODO(7): UARTIMSC: enable RXIM and RTIM (receive timeout: why is that one needed too?),
     * then irq_enable(IRQ_UART0). */
}

/* ===================================================== C. button ===== */

static volatile uint32_t presses;

/* TODO(8): add to the vector table at 16 + 21. */
void IO_IRQ_BANK0_Handler(void)
{
    /* TODO(9):
     *  - acknowledge: write the GPIO15 EDGE_LOW bit to IO_BANK0 INTR1 (write-1-to-clear)
     *  - debounce: ignore edges within 30 ms of the last accepted one (use millis())
     *  - presses++ */
}

static void button_init(void)
{
    gpio_init_input(BUTTON_PIN, true);
    /* TODO(10): IO_BANK0 PROC0_INTE1: enable EDGE_LOW for GPIO15; irq_enable(IRQ_IO_BANK0) */
}

/* ===================================================== D. a race ===== */

/* The ISR keeps these two equal. Does main always see them equal? */
static volatile uint32_t pair_a, pair_b;
static volatile uint32_t torn_reads;

void race_tick(void)
{
    pair_a++;
    pair_b++;
}

static void race_check(void)
{
    /* TODO(11) (after you've seen torn_reads go up): protect these two reads
     * with irq_save()/irq_restore(). */
    uint32_t a = pair_a;
    for (volatile int i = 0; i < 20; i++) {   /* widen the window to make it easy to see */
    }
    uint32_t b = pair_b;
    if (a != b)
        torn_reads++;
}

/* ===================================================== shell ===== */

static void handle_line(const char *line)
{
    if (line[0] == 'u')
        uprintf("uptime %u ms\n", millis());
    else if (line[0] == 'l')
        gpio_toggle(LED_PIN);
    else if (line[0] == 's')
        uprintf("presses=%u torn=%u rx_dropped=%u rx_count=%u\n", presses, torn_reads, rx_dropped,
                rb_count(&rx_rb));
    else
        uprintf("commands: u(ptime) l(ed) s(tats)\n");
}

int main(void)
{
    gpio_init();
    gpio_init_output(LED_PIN);
    clocks_init();
    uart_init(115200, clocks_sys_hz());
    uprintf("\n=== lesson 14: interrupts ===\n");

    systick_init_1ms();
    uart_rx_irq_init();
    button_init();

    char line[32];
    unsigned len = 0;
    uint32_t next_blink = 0;

    for (;;) {
        uint8_t c;
        while (rb_get(&rx_rb, &c)) {
            if (c == '\r' || c == '\n') {
                line[len] = '\0';
                if (len)
                    handle_line(line);
                len = 0;
            } else if (len < sizeof line - 1) {
                line[len++] = (char)c;
            }
        }

        if ((int32_t)(millis() - next_blink) >= 0) {   /* why the cast to int32_t? */
            next_blink += 500;
            gpio_toggle(LED_PIN);
        }

        race_check();
        /* Stretch: __asm__ volatile("wfi"); here. What changes, and why does part D then behave differently? */
    }
}
