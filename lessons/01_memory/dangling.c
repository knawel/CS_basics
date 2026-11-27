/*
 * dangling.c: BROKEN ON PURPOSE. Do not fix this file; fix it in fixed.c.
 *
 * 1. Read it and PREDICT the output. Write the prediction in NOTES.md.
 * 2. make run P=dangling
 * 3. make asan P=dangling
 * 4. Build it with -O2 too (see the README) and compare.
 */
#include <stdio.h>

char *make_greeting(const char *name)
{
    char buf[32];
    snprintf(buf, sizeof buf, "hello, %s", name);
    return buf;                 /* read the compiler warning for this line */
}

int *make_counter(void)
{
    int counter = 100;
    return &counter;
}

static void innocent_bystander(void)
{
    volatile char scratch[64];
    for (int i = 0; i < 64; i++)
        scratch[i] = 'X';
}

int main(void)
{
    char *greeting = make_greeting("pico");
    int *counter = make_counter();

    printf("1st: greeting=\"%s\" counter=%d\n", greeting, *counter);
    innocent_bystander();
    printf("2nd: greeting=\"%s\" counter=%d\n", greeting, *counter);
    return 0;
}
