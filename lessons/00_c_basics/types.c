/*
 * types.c: numbers in C are not Python numbers.
 *
 * In Python an int is an arbitrary-precision object. In C an int is a fixed
 * number of bits in a register, and the rules for what happens at the edges
 * are different (and sometimes "undefined").
 *
 * BEFORE running: copy the "predict" table from the README into NOTES.md and
 * fill it in. Then:
 *
 *   make run P=types
 *   make asan P=types      # same program with the Undefined Behaviour Sanitizer
 */
#include <stdio.h>
#include <stdint.h>    /* int8_t, uint32_t, ...: fixed-width types */
#include <stddef.h>    /* size_t */
#include <limits.h>    /* INT_MAX, ... */

/* Prints "sizeof(T) = N". #T turns the argument into a string ("int"). */
#define SHOW_SIZE(T) printf("  sizeof(%-14s) = %zu\n", #T, sizeof(T))

static void sizes(void)
{
    printf("== sizes (bytes) on THIS machine\n");
    SHOW_SIZE(char);
    SHOW_SIZE(int);
    /* TODO(2): add SHOW_SIZE lines for:
     *   short, long, long long, float, double, size_t, void *,
     *   int8_t, uint16_t, int32_t, uint64_t
     * Predict each one first. Which of them could be different on the Pico 2? */
}

static void integer_division(void)
{
    printf("== division (compare with Python: 7 // 2, -7 // 2, -7 %% 2)\n");
    printf("   7 / 2   = %d\n", 7 / 2);
    printf("  -7 / 2   = %d\n", -7 / 2);
    printf("  -7 %% 2   = %d\n", -7 % 2);     /* %% prints a literal % */
    printf("   7 / 2.0 = %f\n", 7 / 2.0);
}

static void unsigned_wraparound(void)
{
    printf("== unsigned arithmetic wraps around (defined behaviour)\n");
    uint8_t  small = 250;
    small = small + 10;
    printf("  uint8_t 250 + 10    = %u\n", small);

    unsigned int zero = 0;
    printf("  0u - 1              = %u\n", zero - 1);
    printf("  0u - 1 in hex       = 0x%x\n", zero - 1);
}

static void signed_overflow(void)
{
    printf("== signed overflow is UNDEFINED behaviour\n");
    int big = INT_MAX;
    printf("  INT_MAX             = %d\n", big);
    printf("  INT_MAX + 1         = %d\n", big + 1);   /* what does `make asan` say? */
}

static void chars_are_numbers(void)
{
    printf("== a char is just a small integer\n");
    char c = 'A';
    printf("  'A' as %%c = %c, as %%d = %d\n", c, c);
    printf("  'A' + 1  = %c\n", c + 1);
    printf("  '7' - '0' = %d\n", '7' - '0');
}

static void mixed_signedness(void)
{
    printf("== mixing signed and unsigned\n");
    int minus_one = -1;
    unsigned int one = 1;
    printf("  -1 < 1u is %s\n", (minus_one < one) ? "true" : "false");
    printf("  (unsigned)-1 = %u\n", (unsigned int)minus_one);
}

static void floats(void)
{
    printf("== floats are the same IEEE 754 doubles Python uses\n");
    printf("  0.1 + 0.2       = %.17f\n", 0.1 + 0.2);
    printf("  0.1f + 0.2f     = %.17f\n", 0.1f + 0.2f);   /* float, not double */
    printf("  (int)3.99       = %d\n", (int)3.99);
    printf("  (int)-3.99      = %d\n", (int)-3.99);
}

int main(void)
{
    sizes();
    integer_division();
    unsigned_wraparound();
    signed_overflow();
    chars_are_numbers();
    mixed_signedness();
    floats();
    return 0;
}
