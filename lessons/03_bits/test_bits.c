#include "bits.h"
#include "test.h"

static void test_single_bits(void)
{
    CHECK_EQ(bit_set(0, 0), 1);
    CHECK_EQ(bit_set(0, 31), 0x80000000u);
    CHECK_EQ(bit_set(0xF0, 4), 0xF0);
    CHECK_EQ(bit_clear(0xFF, 3), 0xF7);
    CHECK_EQ(bit_clear(0x80000000u, 31), 0);
    CHECK_EQ(bit_toggle(0x0F, 0), 0x0E);
    CHECK_EQ(bit_toggle(0x0F, 7), 0x8F);
    CHECK(bit_test(0x80000000u, 31));
    CHECK(!bit_test(0x7FFFFFFFu, 31));
}

static void test_fields(void)
{
    CHECK_EQ(field_mask(0), 0);
    CHECK_EQ(field_mask(1), 1);
    CHECK_EQ(field_mask(4), 0xF);
    CHECK_EQ(field_mask(32), 0xFFFFFFFFu);
    CHECK_EQ(field_get(0xABCD1234u, 8, 8), 0x12);
    CHECK_EQ(field_get(0xABCD1234u, 28, 4), 0xA);
    CHECK_EQ(field_get(0xABCD1234u, 0, 32), 0xABCD1234u);
    CHECK_EQ(field_set(0xFFFFFFFFu, 4, 4, 0x0), 0xFFFFFF0Fu);
    CHECK_EQ(field_set(0x00000000u, 4, 4, 0xA), 0x000000A0u);
    CHECK_EQ(field_set(0x00000000u, 4, 4, 0x1F), 0x000000F0u);   /* too-wide value is masked */
    CHECK_EQ(field_set(0x12345678u, 0, 32, 0xCAFEBABEu), 0xCAFEBABEu);
}

static void test_counting(void)
{
    CHECK(is_pow2(1));
    CHECK(is_pow2(1024));
    CHECK(is_pow2(0x80000000u));
    CHECK(!is_pow2(0));
    CHECK(!is_pow2(1023));
    CHECK_EQ(popcount32(0), 0);
    CHECK_EQ(popcount32(0xFFFFFFFFu), 32);
    CHECK_EQ(popcount32(0xA5), 4);
    CHECK_EQ(lowest_set_bit(0), -1);
    CHECK_EQ(lowest_set_bit(1), 0);
    CHECK_EQ(lowest_set_bit(0x80000000u), 31);
    CHECK_EQ(lowest_set_bit(0x50), 4);
}

static void test_reorder(void)
{
    CHECK_EQ(reverse8(0x01), 0x80);
    CHECK_EQ(reverse8(0xF0), 0x0F);
    CHECK_EQ(reverse8(0xA6), 0x65);
    CHECK_EQ(bswap32(0x11223344u), 0x44332211u);
    CHECK_EQ(bswap32(bswap32(0xDEADBEEFu)), 0xDEADBEEFu);
}

static void test_byte_streams(void)
{
    const uint8_t a[] = {0x12, 0x34, 0x56, 0x78};
    CHECK_EQ(load_be16(a), 0x1234);
    CHECK_EQ(load_le32(a), 0x78563412u);

    uint8_t out[4] = {0};
    store_be16(out, 0x7FC0);              /* last byte address of a 24LC256: 0x7FFF */
    CHECK_EQ(out[0], 0x7F);
    CHECK_EQ(out[1], 0xC0);
    store_le32(out, 0xCAFEBABEu);
    CHECK_EQ(out[0], 0xBE);
    CHECK_EQ(out[3], 0xCA);

    /* Your laptop is little-endian: memcpy of a uint32_t gives the same bytes. */
    uint32_t v = 0xCAFEBABEu;
    uint8_t raw[4];
    memcpy(raw, &v, 4);
    CHECK_EQ(load_le32(raw), v);
}

static void test_pad(void)
{
    const uint32_t reset_value = 0x116;   /* the real reset value: decode it bit by bit (Q1) */
    uint32_t p = pad_configure(reset_value, DRIVE_8MA, PULL_UP);
    CHECK(!bit_test(p, 8));               /* ISO cleared */
    CHECK(!bit_test(p, 7));               /* OD cleared  */
    CHECK(bit_test(p, 6));                /* IE set      */
    CHECK_EQ(field_get(p, 4, 2), DRIVE_8MA);
    CHECK(bit_test(p, 3));                /* PUE */
    CHECK(!bit_test(p, 2));               /* PDE */
    CHECK(bit_test(p, 1));                /* SCHMITT untouched */
    CHECK_EQ(field_get(p, 9, 23), 0);     /* reserved bits untouched */

    p = pad_configure(p, DRIVE_2MA, PULL_NONE);
    CHECK(!bit_test(p, 3));
    CHECK(!bit_test(p, 2));
    CHECK_EQ(field_get(p, 4, 2), DRIVE_2MA);
}

int main(void)
{
    RUN(test_single_bits);
    RUN(test_fields);
    RUN(test_counting);
    RUN(test_reorder);
    RUN(test_byte_streams);
    RUN(test_pad);
    return TEST_REPORT();
}
