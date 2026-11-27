#ifndef UART_H
#define UART_H
#include <stdbool.h>
#include <stdint.h>

/* Pure maths (host-tested). The PL011 baud divisor is a 16.6 fixed-point number:
 *    divisor = clk / (16 * baud) = ibrd + fbrd / 64
 * Round to the NEAREST 1/64, clamp ibrd to 1..65535. Returns the real baud rate achieved. */
uint32_t uart_baud_divisors(uint32_t clk_hz, uint32_t baud, uint32_t *ibrd, uint32_t *fbrd);

/* UART0 on GPIO0 (TX) and GPIO1 (RX), 8N1, FIFOs on. clk_peri must already run. */
void uart_init(uint32_t baud, uint32_t clk_peri_hz);

void uart_putc(char c);          /* blocks while the TX FIFO is full */
void uart_puts(const char *s);   /* converts "\n" into "\r\n" */
bool uart_readable(void);
char uart_getc(void);            /* blocks until a byte arrives */

#endif
