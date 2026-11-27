/*
 * main.c: blink the Pico 2 LED (GPIO 25) by writing registers directly.
 *
 * You may NOT include any SDK header. Every address below comes from the
 * RP2350 datasheet. Find it there first, then double-check by grepping the
 * SDK's regs/*.h files (see docs/datasheets.md).
 */
#include <stdint.h>

#define REG(addr) (*(volatile uint32_t *)(addr))

/* RP2040/RP2350 peripheral registers have ATOMIC ALIASES: writing to
 * base+offset+0x2000 sets bits, +0x3000 clears bits (and +0x1000 XORs),
 * without a read-modify-write. Datasheet: "Atomic Register Access". */
#define ALIAS_SET 0x2000u
#define ALIAS_CLR 0x3000u

/* TODO(8): fill in the addresses and bits. Each TODO is a compile error until you do. */
#define RESETS_BASE         TODO    /* "Address map" */
#define RESETS_RESET        (RESETS_BASE + TODO)
#define RESETS_RESET_DONE   (RESETS_BASE + TODO)
#define RESET_IO_BANK0      (1u << TODO)
#define RESET_PADS_BANK0    (1u << TODO)

#define IO_BANK0_BASE       TODO
#define GPIO25_CTRL         (IO_BANK0_BASE + TODO)  /* FUNCSEL lives here */
#define FUNCSEL_SIO         TODO

#define PADS_BANK0_BASE     TODO
#define PADS_GPIO25         (PADS_BANK0_BASE + TODO)
#define PADS_ISO            (1u << 8)               /* you met this register in lesson 03 */
#define PADS_OD             (1u << 7)

#define SIO_BASE            TODO                    /* SIO is NOT on the APB bus: no atomic aliases! */
#define SIO_GPIO_OE_SET     (SIO_BASE + TODO)
#define SIO_GPIO_OUT_XOR    (SIO_BASE + TODO)

#define LED_PIN 25u

/* Startup self-test: if your .data copy or .bss zeroing is broken, these are wrong. */
static volatile uint32_t magic = 0xC0FFEEu;   /* .data */
static volatile uint32_t zero;                /* .bss  */
static volatile uint32_t delay_loops = 400000u;

static void delay(uint32_t n)
{
    for (volatile uint32_t i = 0; i < n; i++) {
    }
}

static void unreset(uint32_t bits)
{
    /* TODO(9): take the peripherals in `bits` out of reset (clear their bits in
     * RESETS_RESET using the atomic CLR alias), then wait until RESET_DONE shows
     * all of them as done. */
    (void)bits;
}

int main(void)
{
    unreset(RESET_IO_BANK0 | RESET_PADS_BANK0);

    /* TODO(10): connect GPIO 25 to the SIO (FUNCSEL) */

    /* TODO(11): configure the pad: clear ISO (isolation) and OD (output disable) */

    /* TODO(12): enable the output driver for LED_PIN in the SIO */

    /* Fast blinking = the startup self-test failed. Slow blinking = all good. */
    if (magic != 0xC0FFEEu || zero != 0)
        delay_loops = 50000u;

    for (;;) {
        /* TODO(13): toggle the LED with GPIO_OUT_XOR */
        delay(delay_loops);
    }
}
