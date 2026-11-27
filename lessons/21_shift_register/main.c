/*
 * lesson 21: 8 LEDs on a 74HC595, driven three ways.
 * Wiring: see README. The pot (ADC0 = GP26) controls the bar graph in mode 3.
 */
#include <stdio.h>
#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "hc595.h"
#include "hc595_spi.h"
#include "pico/stdlib.h"

#define PIN_SER   19
#define PIN_SRCLK 18
#define PIN_RCLK  17

/* ---- platform glue: hc595_t.set_pin → SDK gpio ---- */
static const unsigned pin_map[] = {[HC595_SER] = PIN_SER, [HC595_SRCLK] = PIN_SRCLK, [HC595_RCLK] = PIN_RCLK};

static void pico_set_pin(void *ctx, hc595_pin_t pin, bool high)
{
    (void)ctx;
    gpio_put(pin_map[pin], high);
    /* TODO(1): the 595 needs ~20 ns setup/pulse times at 3.3 V (datasheet: "Timing
     * requirements"). At 150 MHz one instruction is ~6.7 ns. Is a delay needed here? Measure! */
}

static void bitbang_init(hc595_t *h)
{
    for (unsigned i = 0; i < 3; i++) {
        gpio_init(pin_map[i]);
        gpio_set_dir(pin_map[i], GPIO_OUT);
        gpio_put(pin_map[i], 0);
    }
    h->set_pin = pico_set_pin;
    h->ctx = NULL;
    h->n_chips = 1;
}

static uint8_t bar(uint16_t adc12)      /* 0..4095 → 0..8 LEDs lit from QA upwards */
{
    /* TODO(3) */
    (void)adc12;
    return 0;
}

int main(void)
{
    stdio_init_all();
    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);

    hc595_t h;
    bitbang_init(&h);

    /* Mode 1: bit-banged "Knight Rider" */
    /* TODO(2): bounce a single lit LED from QA to QH and back, 3 times, 60 ms per step. */

    /* Mode 2: measure: how long does one hc595_write take? */
    uint64_t t0 = time_us_64();
    for (int i = 0; i < 1000; i++)
        hc595_write(&h, (const uint8_t[]){(uint8_t)i});
    printf("bit-bang: %.2f us per byte\n", (double)(time_us_64() - t0) / 1000.0);

    hc595_spi_init(1, 10 * 1000 * 1000);
    t0 = time_us_64();
    for (int i = 0; i < 1000; i++)
        hc595_spi_write((const uint8_t[]){(uint8_t)i});
    printf("SPI @10 MHz: %.2f us per byte\n", (double)(time_us_64() - t0) / 1000.0);

    /* Mode 3: bar graph from the potentiometer, via SPI */
    for (;;) {
        uint16_t raw = adc_read();
        hc595_spi_write((const uint8_t[]){bar(raw)});
        sleep_ms(20);
    }
}
