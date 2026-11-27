/*
 * lesson 24: the SSD1306 OLED. Same I2C bus as the EEPROM (lesson 23).
 */
#include <stdio.h>
#include "hardware/adc.h"
#include "i2c_bus_pico.h"
#include "pico/stdlib.h"
#include "ssd1306.h"

#define PIN_SDA 4
#define PIN_SCL 5

static ssd1306_t oled;      /* 1 KB framebuffer: why static and not a local in main()? */

static void screen_hello(void)
{
    gfx_clear(&oled);
    gfx_rect(&oled, 0, 0, 128, 64, false);
    gfx_text(&oled, 4, 4, "HELLO PICO 2");
    gfx_line(&oled, 0, 63, 127, 0);
    ssd1306_flush(&oled);
}

/* A scrolling graph of the potentiometer: one new column per frame. */
static uint8_t history[128];

static void screen_graph(uint16_t adc12, unsigned fps)
{
    /* TODO(1): shift `history` left by one, append the new value scaled to 0..47,
     * draw it as connected lines in the lower 48 rows, and print the value + fps at the top. */
    (void)adc12; (void)fps; (void)history;
}

int main(void)
{
    stdio_init_all();
    i2c_bus_t bus;
    i2c_bus_pico_init(&bus, i2c0, PIN_SDA, PIN_SCL, 400 * 1000);
    if (ssd1306_init(&oled, &bus, SSD1306_ADDR) != I2C_OK)
        printf("no OLED at 0x%02x\n", SSD1306_ADDR);

    screen_hello();
    sleep_ms(1500);

    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);

    unsigned frames = 0, fps = 0;
    uint64_t t_sec = time_us_64(), t_flush_total = 0;
    for (;;) {
        screen_graph(adc_read(), fps);
        uint64_t t0 = time_us_64();
        ssd1306_flush(&oled);
        t_flush_total += time_us_64() - t0;
        frames++;
        if (time_us_64() - t_sec >= 1000000) {
            fps = frames;
            printf("fps=%u, flush avg=%llu us\n", fps, (unsigned long long)(t_flush_total / frames));
            frames = 0;
            t_flush_total = 0;
            t_sec += 1000000;
        }
    }
}
