/* demo.c: make run P=demo   (prints addresses before/after sorting) */
#include <stdlib.h>
#include <time.h>
#include "sensor.h"

static int random_raw(void) { return rand() % 1024; }

int main(void)
{
    srand((unsigned)time(NULL));
    SensorBank bank;                 /* on the stack, no malloc */
    bank_fill(&bank, BANK_CAPACITY, random_raw);
    bank_calibrate(&bank);
    bank_print(&bank, "before");
    bank_sort_bubble(&bank);
    bank_print(&bank, "after bubble sort");
    bank_sort_by(&bank, cmp_by_name_desc);
    bank_print(&bank, "by name, descending");
    return 0;
}
