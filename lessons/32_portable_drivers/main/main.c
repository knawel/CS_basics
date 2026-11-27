/*
 * lesson 32: the SAME drivers and the SAME EEPROM chip, now on the ESP32.
 *
 * Move the 24LC256 (with its log written by the Pico 2 in lesson 23!) and the OLED
 * to the ESP32: SDA = GPIO 21, SCL = GPIO 22, 3V3, GND.
 */
#include <stdio.h>
#include "eeprom_24lc256.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "i2c_bus_esp32.h"
#include "logstore.h"
#include "ssd1306.h"

#define LOG_BASE  0x0000u        /* must match lesson 23! */
#define LOG_SLOTS 256u

static ssd1306_t oled;

void app_main(void)
{
    i2c_bus_t bus;
    if (i2c_bus_esp32_init(&bus, 21, 22, 400 * 1000) != I2C_OK)
        printf("I2C init failed\n");

    eeprom_t ee;
    ee_init(&ee, &bus, EE_ADDR_BASE);
    logstore_t log;
    int r = log_open(&log, &ee, LOG_BASE, LOG_SLOTS);
    printf("log_open=%d: %u records written by the Pico, next seq %lu\n", r, log.count,
           (unsigned long)log.next_seq);

    ssd1306_init(&oled, &bus, SSD1306_ADDR);

    for (;;) {
        /* TODO(3): show the newest 4 records on the OLED (seq + value), then append a new
         * record from the ESP32 every 5 s with esp_timer_get_time()/1000 as the timestamp.
         * Then move the chips back to the Pico: does lesson 23 read the ESP32's records? */
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
