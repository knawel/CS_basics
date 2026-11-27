/*
 * lesson 22: PIO.
 *   Part A: the 74HC595 driven by your PIO program (same wiring as lesson 21)
 *   Part B: a frequency counter. Test signal: PWM on GP15, wired to GP14.
 */
#include <stdio.h>
#include "edge_counter.pio.h"
#include "hardware/clocks.h"
#include "hardware/pio.h"
#include "hardware/pwm.h"
#include "hc595.pio.h"
#include "pico/stdlib.h"

#define PIN_SER   19
#define PIN_SRCLK 18
#define PIN_RCLK  17
#define PIN_PWM   15
#define PIN_COUNT 14

static uint32_t counter_read(PIO pio, uint sm)
{
    /* Force two instructions into the running state machine:
     *   mov isr, ~x   (x counts down from ~0, so ~x = number of edges)
     *   push          (ISR → RX FIFO) */
    pio_sm_exec(pio, sm, pio_encode_mov_not(pio_isr, pio_x));
    pio_sm_exec(pio, sm, pio_encode_push(false, true));
    return pio_sm_get_blocking(pio, sm);
}

static void pwm_start(uint pin, uint32_t freq_hz)
{
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(pin);
    uint32_t sys = clock_get_hz(clk_sys);
    uint32_t div = 1;
    while (sys / div / freq_hz > 65536)
        div++;
    uint32_t top = sys / div / freq_hz - 1;
    pwm_set_clkdiv_int_frac(slice, (uint8_t)div, 0);
    pwm_set_wrap(slice, (uint16_t)top);
    pwm_set_gpio_level(pin, (uint16_t)((top + 1) / 2));
    pwm_set_enabled(slice, true);
    printf("PWM: requested %lu Hz, real %lu Hz\n", (unsigned long)freq_hz,
           (unsigned long)(sys / div / (top + 1)));
}

int main(void)
{
    stdio_init_all();
    PIO pio = pio0;

    /* ---- Part A ---- */
    uint off_595 = pio_add_program(pio, &hc595_program);
    uint sm_595 = pio_claim_unused_sm(pio, true);
    hc595_program_init(pio, sm_595, off_595, PIN_SER, PIN_SRCLK, PIN_RCLK, 8, 1e6f);
    for (int i = 0; i < 16; i++) {
        hc595_pio_put(pio, sm_595, (uint32_t)(1u << (i % 8)) << 24);
        sleep_ms(80);
    }

    /* ---- Part B ---- */
    uint off_cnt = pio_add_program(pio, &edge_counter_program);
    uint sm_cnt = pio_claim_unused_sm(pio, true);
    edge_counter_program_init(pio, sm_cnt, off_cnt, PIN_COUNT);
    pwm_start(PIN_PWM, 10000);

    uint32_t last = counter_read(pio, sm_cnt);
    for (;;) {
        sleep_ms(1000);
        uint32_t now = counter_read(pio, sm_cnt);
        printf("measured %lu Hz\n", (unsigned long)(now - last));
        /* TODO(B2): show the frequency on the 595 LEDs as a log2 bar graph */
        last = now;
    }
}
