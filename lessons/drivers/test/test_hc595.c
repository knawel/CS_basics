#include "fake_hc595.h"
#include "test.h"

/* In the model, bit 0 of shift[] is the FIRST stage (QA). A bit shifted in first travels
 * towards QH (bit 7) and then on into the next chip. */

static void test_single_chip(void)
{
    fake_hc595_t f;
    hc595_t h;
    fake_hc595_attach(&f, &h, 1);
    hc595_write(&h, (const uint8_t[]){0x81});
    CHECK_EQ(f.out[0], 0x81);
    hc595_write(&h, (const uint8_t[]){0x01});   /* QA only: is your bit order right? */
    CHECK_EQ(f.out[0], 0x01);
    CHECK_EQ(f.srclk_edges, 16);
    CHECK_EQ(f.rclk_edges, 2);
}

static void test_chain(void)
{
    fake_hc595_t f;
    hc595_t h;
    fake_hc595_attach(&f, &h, 3);
    hc595_write(&h, (const uint8_t[]){0x11, 0x22, 0x33});
    CHECK_EQ(f.out[0], 0x11);
    CHECK_EQ(f.out[1], 0x22);
    CHECK_EQ(f.out[2], 0x33);
    CHECK_EQ(f.out_changes, 1);                 /* outputs changed ONCE: no flicker while shifting */
}

int main(void)
{
    RUN(test_single_chip);
    RUN(test_chain);
    return TEST_REPORT();
}
