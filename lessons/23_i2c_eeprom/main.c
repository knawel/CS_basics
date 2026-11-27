/*
 * lesson 23: I2C bus scan, EEPROM test, and a data logger that survives power loss.
 * Wiring: README. Serial console via the debug probe.
 */
#include <stdio.h>
#include <string.h>
#include "eeprom_24lc256.h"
#include "hardware/adc.h"
#include "i2c_bus_pico.h"
#include "logstore.h"
#include "pico/stdlib.h"

#define PIN_SDA 4
#define PIN_SCL 5
#define LOG_BASE   0x0000u
#define LOG_SLOTS  256u          /* 256 * 16 = 4 KB of the 32 KB */

static void i2c_scan(i2c_bus_t *bus)
{
    printf("I2C scan:\n   ");
    for (int col = 0; col < 16; col++)
        printf(" %x ", col);
    /* TODO(2): for every address 0x08..0x77, try a 1-byte READ (why a read and not a write?)
     * and print a table like `i2cdetect`: the address in hex if it answered, "--" if not. */
    (void)bus;
    printf("\n");
}

static void eeprom_selftest(eeprom_t *ee)
{
    /* TODO(3): write a 100-byte pattern at 0x7F00 (crosses pages), read it back, compare,
     * and print how long the write took (time_us_64). Restore what was there before! */
    (void)ee;
}

int main(void)
{
    stdio_init_all();
    sleep_ms(500);
    printf("\n=== lesson 23: I2C EEPROM ===\n");

    i2c_bus_t bus;
    i2c_bus_pico_init(&bus, i2c0, PIN_SDA, PIN_SCL, 100 * 1000);
    i2c_scan(&bus);

    eeprom_t ee;
    ee_init(&ee, &bus, EE_ADDR_BASE);
    eeprom_selftest(&ee);

    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);

    logstore_t log;
    int r = log_open(&log, &ee, LOG_BASE, LOG_SLOTS);
    printf("log_open: %d, %u records, next seq %lu\n", r, log.count, (unsigned long)log.next_seq);
    for (uint16_t i = log.count > 5 ? log.count - 5 : 0; i < log.count; i++) {
        log_entry_t e;
        if (log_get(&log, i, &e) == EE_OK)
            printf("  #%lu  t=%lu ms  value=%ld\n", (unsigned long)e.seq, (unsigned long)e.time_ms,
                   (long)e.value);
    }

    /* Log the pot every 2 s. Unplug the Pico in the middle and plug it back in:
     * the log must continue where it stopped. */
    for (;;) {
        sleep_ms(2000);
        int32_t v = adc_read();
        r = log_append(&log, to_ms_since_boot(get_absolute_time()), v);
        printf("logged #%lu value=%ld (%d)\n", (unsigned long)(log.next_seq - 1), (long)v, r);
    }
}
