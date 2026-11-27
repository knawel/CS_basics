#include <stdint.h>
#include "ringbuf.h"
#include "test.h"

static void test_init(void)
{
    ringbuf_t rb;
    uint8_t s[16];
    CHECK(!rb_init(&rb, s, 0));
    CHECK(!rb_init(&rb, s, 12));
    CHECK(rb_init(&rb, s, 16));
    CHECK_EQ(rb_capacity(&rb), 16);
    CHECK(rb_is_empty(&rb));
    CHECK(!rb_is_full(&rb));
    CHECK_EQ(rb_free(&rb), 16);
}

static void test_put_get_fifo(void)
{
    ringbuf_t rb;
    uint8_t s[4], b = 0;
    rb_init(&rb, s, 4);
    CHECK(rb_put(&rb, 'a'));
    CHECK(rb_put(&rb, 'b'));
    CHECK_EQ(rb_count(&rb), 2);
    CHECK(rb_peek(&rb, &b));
    CHECK_EQ(b, 'a');
    CHECK_EQ(rb_count(&rb), 2);          /* peek doesn't consume */
    CHECK(rb_get(&rb, &b));
    CHECK_EQ(b, 'a');
    CHECK(rb_get(&rb, &b));
    CHECK_EQ(b, 'b');
    CHECK(!rb_get(&rb, &b));
    CHECK(rb_is_empty(&rb));
}

static void test_full_uses_every_slot(void)
{
    ringbuf_t rb;
    uint8_t s[4];
    rb_init(&rb, s, 4);
    for (int i = 0; i < 4; i++)
        CHECK(rb_put(&rb, (uint8_t)i));
    CHECK(rb_is_full(&rb));
    CHECK(!rb_put(&rb, 99));              /* dropped */
    CHECK_EQ(rb_count(&rb), 4);
}

static void test_wraps_around_storage(void)
{
    ringbuf_t rb;
    uint8_t s[4], b;
    rb_init(&rb, s, 4);
    for (int round = 0; round < 10; round++) {
        CHECK(rb_put(&rb, (uint8_t)(round * 2)));
        CHECK(rb_put(&rb, (uint8_t)(round * 2 + 1)));
        CHECK(rb_get(&rb, &b));
        CHECK_EQ(b, round * 2);
        CHECK(rb_get(&rb, &b));
        CHECK_EQ(b, round * 2 + 1);
    }
}

static void test_counter_overflow(void)
{
    /* Pretend the buffer has been running for a long time: counters near 2^32. */
    ringbuf_t rb;
    uint8_t s[8], b;
    rb_init(&rb, s, 8);
    rb.head = rb.tail = UINT32_MAX - 2;
    for (int i = 0; i < 6; i++)
        CHECK(rb_put(&rb, (uint8_t)(100 + i)));   /* head wraps past 0 */
    CHECK_EQ(rb_count(&rb), 6);
    CHECK_EQ(rb_free(&rb), 2);
    for (int i = 0; i < 6; i++) {
        CHECK(rb_get(&rb, &b));
        CHECK_EQ(b, 100 + i);
    }
    CHECK(rb_is_empty(&rb));
}

static void test_bulk(void)
{
    ringbuf_t rb;
    uint8_t s[8], out[16] = {0};
    const uint8_t msg[] = "HelloWorld";      /* 10 chars + '\0' */
    rb_init(&rb, s, 8);
    CHECK_EQ(rb_write(&rb, msg, 10), 8);     /* only 8 fit */
    CHECK_EQ(rb_read(&rb, out, 3), 3);
    CHECK(memcmp(out, "Hel", 3) == 0);
    CHECK_EQ(rb_write(&rb, msg + 8, 2), 2);  /* "ld" goes across the end of storage */
    CHECK_EQ(rb_read(&rb, out, 16), 7);
    CHECK(memcmp(out, "loWorld", 7) == 0);
}

int main(void)
{
    RUN(test_init);
    RUN(test_put_get_fifo);
    RUN(test_full_uses_every_slot);
    RUN(test_wraps_around_storage);
    RUN(test_counter_overflow);
    RUN(test_bulk);
    return TEST_REPORT();
}
