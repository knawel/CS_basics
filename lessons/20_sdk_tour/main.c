/*
 * main.c: lesson 13's program again, now with the Pico SDK.
 * Count the lines. Then find out what each SDK call actually does (README).
 */
#include <stdio.h>
#include "hardware/clocks.h"
#include "pico/stdlib.h"

int main(void)
{
    stdio_init_all();                    /* what clocks are running by the time we get here? */
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    printf("\n=== lesson 20: hello from the Pico SDK ===\n");
    printf("clk_sys = %lu Hz\n", (unsigned long)clock_get_hz(clk_sys));

    for (unsigned n = 0;; n++) {
        gpio_xor_mask(1u << PICO_DEFAULT_LED_PIN);
        printf("tick %u, uptime %llu us\n", n, (unsigned long long)time_us_64());
        sleep_ms(500);
    }
}
