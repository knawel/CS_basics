/*
 * main.c: lesson 13. (Given, but read it: it shows what your drivers can do.)
 * Connect a terminal to the debug probe's serial port: tio -b 115200 /dev/tty.usbmodem*
 */
#include <stdint.h>
#include "clocks.h"
#include "gpio.h"
#include "print.h"
#include "rp2350.h"
#include "uart.h"

extern uint32_t __data_start__, __data_end__, __bss_start__, __bss_end__, __stack_top;
extern const void *vector_table[];

#define DEMCR      0xE000EDFCu
#define DWT_CTRL   0xE0001000u
#define DWT_CYCCNT 0xE0001004u

int main(void)
{
    gpio_init();
    gpio_init_output(LED_PIN);
    clocks_init();
    uart_init(115200, clocks_sys_hz());

    REG(DEMCR) |= 1u << 24;
    REG(DWT_CTRL) |= 1u;

    uprintf("\n\n=== Pico 2 bare metal, lesson 13 ===\n");
    uprintf("clk_sys      %u Hz\n", clocks_sys_hz());
    uprintf("vectors      %p\n", (void *)vector_table);
    uprintf(".data        %p..%p (%u bytes)\n", (void *)&__data_start__, (void *)&__data_end__,
            (unsigned)((char *)&__data_end__ - (char *)&__data_start__));
    uprintf(".bss         %p..%p\n", (void *)&__bss_start__, (void *)&__bss_end__);
    uprintf("stack top    %p, now at %p\n", (void *)&__stack_top, (void *)&(int){0});
    uprintf("printf test  [%5d] [%-5d] [%08x] [%s]\n", -42, 7, 0xBEEFu, "ok");
    uprintf("\ntype something (echoed as hex), 'b' to toggle the LED:\n");

    uint32_t last = REG(DWT_CYCCNT);
    for (;;) {
        if (uart_readable()) {
            char c = uart_getc();
            uprintf("got '%c' = 0x%02x\n", c >= 32 && c < 127 ? c : '.', (unsigned)(uint8_t)c);
            if (c == 'b')
                gpio_toggle(LED_PIN);
        }
        /* once per second. Why is this subtraction right even when CYCCNT wraps around? */
        if (REG(DWT_CYCCNT) - last >= clocks_sys_hz()) {
            last += clocks_sys_hz();
            uprintf("alive, CYCCNT=%u\n", REG(DWT_CYCCNT));
        }
    }
}
