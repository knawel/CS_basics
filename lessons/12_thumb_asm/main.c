/*
 * main.c: a test harness for asm_funcs.S. (Given.)
 *
 * Results are stored in `results[]` and `cycles[]`. Read them with GDB:
 *     (gdb) break all_done
 *     (gdb) continue
 *     (gdb) p results
 *     (gdb) p cycles
 * The LED also reports: slow blink = all pass; N quick flashes then a pause = test N failed.
 */
#include <stdint.h>
#include "gpio.h"
#include "rp2350.h"

uint32_t asm_add3(uint32_t a, uint32_t b, uint32_t c);
uint32_t asm_max(int32_t a, int32_t b);
uint32_t asm_sum(const uint32_t *p, uint32_t n);
void     asm_delay_cycles(uint32_t n);
void     asm_led_toggle(void);
uint32_t asm_call_twice(uint32_t (*fn)(uint32_t), uint32_t x);
void     asm_copy_words(uint32_t *dst, const uint32_t *src, uint32_t n);
uint32_t asm_popcount(uint32_t x);

/* ---- DWT cycle counter (Armv8-M ARM, "Data Watchpoint and Trace") ---- */
#define DEMCR       0xE000EDFCu
#define DWT_CTRL    0xE0001000u
#define DWT_CYCCNT  0xE0001004u

static void cycle_counter_init(void)
{
    REG(DEMCR) |= (1u << 24);    /* TRCENA: switch on the trace/DWT block */
    REG(DWT_CYCCNT) = 0;
    REG(DWT_CTRL) |= 1u;         /* CYCCNTENA */
}
static inline uint32_t cycles_now(void) { return REG(DWT_CYCCNT); }

/* ---- tests ---- */
enum { T_ADD3 = 1, T_MAX, T_SUM, T_DELAY, T_CALL, T_COPY, T_POPCOUNT, N_TESTS };

volatile uint32_t results[N_TESTS];   /* 1 = pass, 0 = fail; index 0 unused */
volatile uint32_t cycles[8];          /* measurements: see names below */
enum { C_DELAY_1000, C_DELAY_10000, C_COPY_SIMPLE_256, C_COPY_C_256 };

static uint32_t times3(uint32_t x) { return 3 * x; }

static uint32_t src_buf[256], dst_buf[256];

static void c_delay(uint32_t n)
{
    for (volatile uint32_t i = 0; i < n; i++) {
    }
}

void all_done(void) { __asm__ volatile("nop"); }   /* breakpoint target */

static void copy_words_c(uint32_t *d, const uint32_t *s, uint32_t n)
{
    for (uint32_t i = 0; i < n; i++)
        d[i] = s[i];
}

int main(void)
{
    gpio_init();
    gpio_init_output(LED_PIN);
    cycle_counter_init();

    results[T_ADD3] = asm_add3(1, 2, 3) == 6 && asm_add3(0xFFFFFFFFu, 1, 5) == 5;
    results[T_MAX]  = asm_max(3, 7) == 7 && asm_max(-5, -9) == (uint32_t)-5 && asm_max(-1, 1) == 1;

    static const uint32_t nums[] = {1, 2, 3, 4, 5, 100000};
    results[T_SUM] = asm_sum(nums, 6) == 100015 && asm_sum(nums, 0) == 0;

    uint32_t t0 = cycles_now();
    asm_delay_cycles(1000);
    cycles[C_DELAY_1000] = cycles_now() - t0;
    t0 = cycles_now();
    asm_delay_cycles(10000);
    cycles[C_DELAY_10000] = cycles_now() - t0;
    results[T_DELAY] = cycles[C_DELAY_10000] > 9500 && cycles[C_DELAY_10000] < 10500;

    results[T_CALL] = asm_call_twice(times3, 5) == 45;

    for (uint32_t i = 0; i < 256; i++)
        src_buf[i] = i * 2654435761u;
    t0 = cycles_now();
    asm_copy_words(dst_buf, src_buf, 256);
    cycles[C_COPY_SIMPLE_256] = cycles_now() - t0;
    results[T_COPY] = 1;
    for (uint32_t i = 0; i < 256; i++)
        if (dst_buf[i] != src_buf[i])
            results[T_COPY] = 0;
    t0 = cycles_now();
    copy_words_c(dst_buf, src_buf, 256);
    cycles[C_COPY_C_256] = cycles_now() - t0;

    results[T_POPCOUNT] = asm_popcount(0) == 0 && asm_popcount(0xFFFFFFFFu) == 32 &&
                          asm_popcount(0xA5) == 4;

    all_done();

    uint32_t first_fail = 0;
    for (uint32_t t = 1; t < N_TESTS && !first_fail; t++)
        if (!results[t])
            first_fail = t;

    for (;;) {
        if (!first_fail) {               /* all pass: blink using YOUR asm only */
            asm_led_toggle();
            asm_delay_cycles(15000000);
        } else {                         /* failure report uses plain C, so it works even with stubs */
            for (uint32_t i = 0; i < first_fail; i++) {
                gpio_put(LED_PIN, 1);
                c_delay(300000);
                gpio_put(LED_PIN, 0);
                c_delay(300000);
            }
            c_delay(2000000);
        }
    }
}
