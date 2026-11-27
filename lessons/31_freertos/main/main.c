/*
 * lesson 31: FreeRTOS tasks, queues, mutexes and priorities.
 *
 *   sensor_task  (prio 5)  reads the pot every 50 ms   ─► queue ─►  display_task (prio 3)
 *   blink_task   (prio 1)  blinks the LED
 *   hog_task     (prio ?)  burns CPU: what happens to the others? (TODO 4)
 *
 * Pot wiper on GPIO 34 (ADC1 channel 6: input-only pin, fine for ADC). LED on GPIO 18.
 */
#include <stdio.h>
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define LED_GPIO 18

typedef struct {
    uint32_t seq;
    int      raw;
    TickType_t when;
} sample_t;

static QueueHandle_t samples;
static SemaphoreHandle_t print_lock;        /* printf from several tasks: why lock? */
static adc_oneshot_unit_handle_t adc;

static void log_line(const char *who, const char *msg, int value)
{
    /* TODO(1): take print_lock, printf "[tick] who: msg value", give it back.
     * Then remove the lock and run again: what do you see? */
    printf("[%lu] %s: %s %d\n", (unsigned long)xTaskGetTickCount(), who, msg, value);
}

static void sensor_task(void *arg)
{
    (void)arg;
    uint32_t seq = 0;
    TickType_t last = xTaskGetTickCount();
    for (;;) {
        sample_t s = {.seq = seq++, .when = xTaskGetTickCount()};
        adc_oneshot_read(adc, ADC_CHANNEL_6, &s.raw);
        /* TODO(2): send to the queue WITHOUT blocking. If it's full, count a drop. */
        vTaskDelayUntil(&last, pdMS_TO_TICKS(50));   /* why DelayUntil and not vTaskDelay? */
    }
}

static void display_task(void *arg)
{
    (void)arg;
    for (;;) {
        sample_t s;
        /* TODO(3): receive with a 1 s timeout; on timeout log "no data". Log every 10th sample.
         * Print the latency (now - s.when) in ticks too. */
        (void)s;
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

static void blink_task(void *arg)
{
    (void)arg;
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    for (int on = 0;; on ^= 1) {
        gpio_set_level(LED_GPIO, on);
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

static void hog_task(void *arg)
{
    (void)arg;
    for (;;) {
        /* busy loop, never blocks */
    }
}

static void stats_task(void *arg)
{
    (void)arg;
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(5000));
        /* TODO(5): print uxTaskGetStackHighWaterMark() for each task (keep their handles),
         * and the queue fill level uxQueueMessagesWaiting(). */
    }
}

void app_main(void)
{
    print_lock = xSemaphoreCreateMutex();
    samples = xQueueCreate(8, sizeof(sample_t));

    adc_oneshot_unit_init_cfg_t unit_cfg = {.unit_id = ADC_UNIT_1};
    adc_oneshot_new_unit(&unit_cfg, &adc);
    adc_oneshot_chan_cfg_t ch_cfg = {.bitwidth = ADC_BITWIDTH_DEFAULT, .atten = ADC_ATTEN_DB_12};
    adc_oneshot_config_channel(adc, ADC_CHANNEL_6, &ch_cfg);

    xTaskCreate(sensor_task, "sensor", 3072, NULL, 5, NULL);
    xTaskCreate(display_task, "display", 3072, NULL, 3, NULL);
    xTaskCreate(blink_task, "blink", 2048, NULL, 1, NULL);
    xTaskCreate(stats_task, "stats", 3072, NULL, 2, NULL);

    /* TODO(4): uncomment, one priority at a time: 0, 2, 4, 6. Pin it to a core with
     * xTaskCreatePinnedToCore(..., 0 or 1). Explain each result (and the watchdog message). */
    /* xTaskCreate(hog_task, "hog", 2048, NULL, 4, NULL); */
    (void)hog_task;
    (void)log_line;
}
