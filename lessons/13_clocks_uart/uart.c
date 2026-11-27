/*
 * uart.c: an ARM PL011 UART driver. The same IP block is in hundreds of chips,
 * so this knowledge transfers well. Datasheet: "UART" chapter.
 */
#include "uart.h"
#include "gpio.h"
#include "rp2350.h"

/* TODO(6): add UART0_BASE and the PL011 register offsets you need to rp2350.h:
 * UARTDR, UARTFR (TXFF, RXFE bits), UARTIBRD, UARTFBRD, UARTLCR_H, UARTCR, and RESET_UART0. */

uint32_t uart_baud_divisors(uint32_t clk_hz, uint32_t baud, uint32_t *ibrd, uint32_t *fbrd)
{
    /* TODO(7): integer maths only (no float!). Hint: compute the divisor in units
     * of 1/128, then round to 1/64. Mind the uint32_t overflow: 8 * 150 MHz fits, 64 * 150 MHz doesn't. */
    (void)clk_hz; (void)baud;
    *ibrd = 1;
    *fbrd = 0;
    return 0;
}

void uart_init(uint32_t baud, uint32_t clk_peri_hz)
{
    /* TODO(8):
     *  a) take UART0 out of reset
     *  b) GPIO0 and GPIO1 → function UART (gpio_set_function)
     *  c) write IBRD and FBRD, THEN LCR_H (the PL011 only latches the divisors on an LCR_H write!)
     *     LCR_H: 8 data bits (WLEN), FIFOs enabled (FEN)
     *  d) CR: UARTEN | TXE | RXE */
    (void)baud; (void)clk_peri_hz;
}

void uart_putc(char c)
{
    /* TODO(9) */
    (void)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n')
            uart_putc('\r');
        uart_putc(*s++);
    }
}

bool uart_readable(void)
{
    return false; /* TODO(9) */
}

char uart_getc(void)
{
    return 0; /* TODO(9) */
}
