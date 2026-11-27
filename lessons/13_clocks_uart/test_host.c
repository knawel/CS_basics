/* Host tests for print.c and the baud maths in uart.c: make test */
#include <limits.h>
#include "print.h"
#include "test.h"
#include "uart.h"

/* uart.c's hardware functions are compiled but never called on the host;
 * this stub only satisfies the linker. */
void gpio_set_function(unsigned pin, unsigned funcsel) { (void)pin; (void)funcsel; }

#define FMT(expected, ...)                                   \
    do {                                                     \
        char b_[64];                                         \
        int n_ = format(b_, sizeof b_, __VA_ARGS__);         \
        CHECK_STR(b_, expected);                             \
        CHECK_EQ(n_, sizeof(expected) - 1);                  \
        if (strcmp(b_, expected) != 0)                       \
            fprintf(stderr, "      got \"%s\"\n", b_);       \
    } while (0)

static void test_plain(void)
{
    FMT("hello", "hello");
    FMT("100%", "100%%");
    FMT("a=X", "a=%c", 'X');
    FMT("[pico]", "[%s]", "pico");
}

static void test_ints(void)
{
    FMT("0", "%d", 0);
    FMT("-42", "%d", -42);
    FMT("2147483647", "%d", INT_MAX);
    FMT("-2147483648", "%d", INT_MIN);
    FMT("4294967295", "%u", 4294967295u);
    FMT("deadbeef", "%x", 0xDEADBEEFu);
    FMT("DEADBEEF", "%X", 0xDEADBEEFu);
}

static void test_width(void)
{
    FMT("   42", "%5d", 42);
    FMT("42   |", "%-5d|", 42);
    FMT("0000002a", "%08x", 42);
    FMT("-0042", "%05d", -42);       /* the sign goes BEFORE the zeros */
    FMT("  ab", "%4s", "ab");
    FMT("0x20000000", "%p", (void *)0x20000000u);
}

static void test_truncation(void)
{
    char small[6];
    int n = format(small, sizeof small, "%s", "truncated");
    CHECK_STR(small, "trunc");
    CHECK_EQ(n, 9);                  /* returns the FULL length, like snprintf */
}

static void test_baud(void)
{
    uint32_t i, f;
    uint32_t real = uart_baud_divisors(12000000u, 115200u, &i, &f);
    CHECK_EQ(i, 6);
    CHECK_EQ(f, 33);
    CHECK(real > 115000 && real < 115300);

    uart_baud_divisors(150000000u, 115200u, &i, &f);   /* after a PLL (stretch) */
    CHECK_EQ(i, 81);
    CHECK_EQ(f, 24);

    uart_baud_divisors(12000000u, 9600u, &i, &f);
    CHECK_EQ(i, 78);
    CHECK_EQ(f, 8);
}

int main(void)
{
    RUN(test_plain);
    RUN(test_ints);
    RUN(test_width);
    RUN(test_truncation);
    RUN(test_baud);
    return TEST_REPORT();
}
