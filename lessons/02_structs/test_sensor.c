#include <stdlib.h>
#include "sensor.h"
#include "test.h"

static const int fake_values[] = {500, 10, 1023, 0, 250, 750, 10, 600, 300, 999, 42, 43};
static size_t fake_pos;
static int fake_raw(void) { return fake_values[fake_pos++]; }

static void fill(SensorBank *b, size_t n)
{
    *b = (SensorBank){0};
    fake_pos = 0;
    bank_fill(b, n, fake_raw);
    bank_calibrate(b);
}

static void test_fill_names_and_count(void)
{
    SensorBank b;
    fill(&b, 10);
    CHECK_EQ(b.count, 10);
    CHECK_EQ(b.items[0].name, 'A');
    CHECK_EQ(b.items[9].name, 'J');
    CHECK_EQ(b.items[2].raw, 1023);
}

static void test_fill_never_overflows(void)
{
    SensorBank b;
    fill(&b, 12);                        /* asks for more than capacity */
    CHECK_EQ(b.count, BANK_CAPACITY);
}

static void test_calibrate(void)
{
    SensorReading r = {.name = 'Z', .raw = 1023};
    sensor_calibrate(&r);
    CHECK(r.calibrated > 131.3f && r.calibrated < 131.5f);
}

static void test_swap(void)
{
    SensorReading a = {'A', 1, 1.0f}, b = {'B', 2, 2.0f};
    reading_swap(&a, &b);
    CHECK_EQ(a.name, 'B');
    CHECK_EQ(b.raw, 1);
}

static int is_sorted_asc(const SensorBank *b)
{
    for (size_t i = 1; i < b->count; i++)
        if (b->items[i - 1].calibrated > b->items[i].calibrated)
            return 0;
    return 1;
}

static void test_bubble_sorts_and_keeps_pairs(void)
{
    SensorBank b;
    fill(&b, 10);
    bank_sort_bubble(&b);
    CHECK(is_sorted_asc(&b));
    CHECK_EQ(b.items[0].raw, 0);
    CHECK_EQ(b.items[0].name, 'D');      /* the name moved WITH its reading */
    CHECK_EQ(b.items[9].name, 'C');
    /* two readings with raw=10: B came before G, and bubble sort is STABLE */
    CHECK_EQ(b.items[1].name, 'B');
    CHECK_EQ(b.items[2].name, 'G');
}

static void test_sort_by_comparators(void)
{
    SensorBank b;
    fill(&b, 10);
    bank_sort_by(&b, cmp_by_name_desc);
    CHECK_EQ(b.items[0].name, 'J');
    CHECK_EQ(b.items[9].name, 'A');
    bank_sort_by(&b, cmp_by_calibrated_asc);
    CHECK(is_sorted_asc(&b));
}

/* qsort wants int (*)(const void *, const void *). Write an adapter. */
static int qsort_adapter(const void *a, const void *b)
{
    return cmp_by_calibrated_asc(a, b);
}

static void test_qsort_with_same_comparator(void)
{
    SensorBank b;
    fill(&b, 10);
    qsort(b.items, b.count, sizeof b.items[0], qsort_adapter);
    CHECK(is_sorted_asc(&b));
}

int main(void)
{
    RUN(test_fill_names_and_count);
    RUN(test_fill_never_overflows);
    RUN(test_calibrate);
    RUN(test_swap);
    RUN(test_bubble_sorts_and_keeps_pairs);
    RUN(test_sort_by_comparators);
    RUN(test_qsort_with_same_comparator);
    return TEST_REPORT();
}
