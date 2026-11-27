/*
 * lesson 30: the ESP32 at register level, compared with the Pico 2 you know.
 * LED + 330 Ω on GPIO 18.
 */
#include <stdint.h>
#include <stdio.h>
#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_cpu.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "soc/gpio_reg.h"

#define LED_GPIO 18

/* TODO(1): from the ESP32 Technical Reference Manual, "GPIO" chapter → register summary:
 * the GPIO block base address and the W1TS / W1TC / ENABLE_W1TS offsets. */
#define MY_GPIO_BASE         0x0 /* TODO */
#define MY_GPIO_OUT_W1TS     (MY_GPIO_BASE + 0x0 /* TODO */)
#define MY_GPIO_OUT_W1TC     (MY_GPIO_BASE + 0x0 /* TODO */)
#define MY_GPIO_ENABLE_W1TS  (MY_GPIO_BASE + 0x0 /* TODO */)

/* Compile-time self-check against ESP-IDF's own headers: the build fails until you're right. */
_Static_assert(MY_GPIO_OUT_W1TS == GPIO_OUT_W1TS_REG, "W1TS address is wrong");
_Static_assert(MY_GPIO_OUT_W1TC == GPIO_OUT_W1TC_REG, "W1TC address is wrong");
_Static_assert(MY_GPIO_ENABLE_W1TS == GPIO_ENABLE_W1TS_REG, "ENABLE_W1TS address is wrong");

#define REG(a) (*(volatile uint32_t *)(a))

static inline uint32_t ccount(void)
{
    uint32_t c;
    /* Xtensa: read the special register CCOUNT (cycle counter): the ESP32's DWT_CYCCNT. */
    __asm__ volatile("rsr %0, ccount" : "=r"(c));
    return c;
}

/* Where does code live? IRAM_ATTR puts a function in internal RAM instead of flash. */
static void IRAM_ATTR in_iram(void) {}
static void in_flash(void) {}
static const char rodata_string[] = "in flash, read through the cache";
static int data_var = 1;
static int bss_var;
static DRAM_ATTR int dram_var = 2;

void app_main(void)
{
    printf("\n=== lesson 30: ESP32 registers ===\n");
    printf("in_iram   %p\nin_flash  %p\nrodata    %p\n.data     %p\n.bss      %p\nDRAM_ATTR %p\nstack     %p\n",
           (void *)in_iram, (void *)in_flash, (void *)rodata_string, (void *)&data_var,
           (void *)&bss_var, (void *)&dram_var, (void *)&(int){0});

    /* Let ESP-IDF configure the pin (IO_MUX + GPIO matrix). Bonus: find out what that involves. */
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    /* TODO(2): toggle the LED 1000 times with gpio_set_level(), measure cycles with ccount(). */
    uint32_t t_hal = 0;

    /* TODO(3): toggle it 1000 times with REG(MY_GPIO_OUT_W1TS/W1TC) = 1u << LED_GPIO, measure. */
    uint32_t t_reg = 0;

    printf("1000 toggles: HAL %lu cycles, registers %lu cycles\n", (unsigned long)t_hal,
           (unsigned long)t_reg);
    printf("esp_cpu_get_cycle_count() == ccount? %lu vs %lu\n",
           (unsigned long)esp_cpu_get_cycle_count(), (unsigned long)ccount());

    for (;;) {
        REG(MY_GPIO_OUT_W1TS) = 1u << LED_GPIO;
        vTaskDelay(pdMS_TO_TICKS(250));
        REG(MY_GPIO_OUT_W1TC) = 1u << LED_GPIO;
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}
