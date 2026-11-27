#include "sensor.h"
#include <stdio.h>

void bank_fill(SensorBank *bank, size_t count, int (*next_raw)(void))
{
    /* TODO(3): fill bank->items[0..count-1], name them 'A'+i, set bank->count.
     * Never write past BANK_CAPACITY, whatever `count` says. */
    (void)bank; (void)count; (void)next_raw;
}

void sensor_calibrate(SensorReading *r)
{
    r->calibrated = 100.0f * ((float)r->raw / 1023.0f) + (float)(r->raw * r->raw) * 0.00003f;
}

void bank_calibrate(SensorBank *bank)
{
    /* TODO(3): calibrate every reading in the bank. */
    (void)bank;
}

void reading_swap(SensorReading *a, SensorReading *b)
{
    /* TODO(3): swap the two structs. How many bytes move? */
    (void)a; (void)b;
}

void bank_sort_bubble(SensorBank *bank)
{
    /* TODO(3): bubble sort ascending by calibrated, with early exit. */
    (void)bank;
}

int cmp_by_calibrated_asc(const SensorReading *a, const SensorReading *b)
{
    /* TODO(4): careful, `return a->calibrated - b->calibrated;` is a bug. Why? */
    (void)a; (void)b;
    return 0;
}

int cmp_by_name_desc(const SensorReading *a, const SensorReading *b)
{
    /* TODO(4) */
    (void)a; (void)b;
    return 0;
}

void bank_sort_by(SensorBank *bank, reading_cmp_fn cmp)
{
    /* TODO(4): your bubble sort again, but call cmp() to compare. */
    (void)bank; (void)cmp;
}

void bank_print(const SensorBank *bank, const char *title)
{
    printf("-- %s (%zu readings) --\n", title, bank->count);
    for (size_t i = 0; i < bank->count; i++) {
        const SensorReading *r = &bank->items[i];
        printf("  [%zu] %p  %c raw=%4d cal=%7.2f\n", i, (const void *)r, r->name, r->raw,
               (double)r->calibrated);
    }
}
