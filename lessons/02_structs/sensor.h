#ifndef SENSOR_H
#define SENSOR_H

#include <stddef.h>
#include <stdint.h>

#define BANK_CAPACITY 10

typedef struct {
    char  name;          /* 'A', 'B', ... */
    int   raw;           /* 0..1023 (10-bit ADC reading) */
    float calibrated;    /* filled in by sensor_calibrate() */
} SensorReading;

typedef struct {
    SensorReading items[BANK_CAPACITY];
    size_t        count;
} SensorBank;

/* A comparison function, like Python's sort(key=...) but in C style:
 * < 0 if a should come before b, > 0 if after, 0 if equal. */
typedef int (*reading_cmp_fn)(const SensorReading *a, const SensorReading *b);

/* Fill `count` readings named 'A', 'B', ... with raw values from next_raw().
 * next_raw is a FUNCTION POINTER: tests pass a predictable fake, the demo
 * passes a random one. On real hardware it would read the ADC. */
void bank_fill(SensorBank *bank, size_t count, int (*next_raw)(void));

/* calibrated = 100 * raw / 1023 + 0.00003 * raw^2 */
void sensor_calibrate(SensorReading *r);
void bank_calibrate(SensorBank *bank);

/* Swap two readings in place. */
void reading_swap(SensorReading *a, SensorReading *b);

/* Bubble sort, ascending by `calibrated`. Must stop early if a pass made no swaps. */
void bank_sort_bubble(SensorBank *bank);

/* Same algorithm, but the order is decided by `cmp`. */
void bank_sort_by(SensorBank *bank, reading_cmp_fn cmp);

/* Comparators to use with bank_sort_by() and with the C library's qsort(). */
int cmp_by_calibrated_asc(const SensorReading *a, const SensorReading *b);
int cmp_by_name_desc(const SensorReading *a, const SensorReading *b);

void bank_print(const SensorBank *bank, const char *title);

#endif
