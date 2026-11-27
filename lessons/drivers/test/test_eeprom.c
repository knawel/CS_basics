#include <string.h>
#include "eeprom_24lc256.h"
#include "fake_24lc256.h"
#include "test.h"

static fake_ee_t chip;
static i2c_bus_t bus;
static eeprom_t ee;

static void setup(void)
{
    fake_ee_attach(&chip, &bus, EE_ADDR_BASE);
    ee_init(&ee, &bus, EE_ADDR_BASE);
}

static void test_single_byte(void)
{
    setup();
    uint8_t v = 0x5A, r = 0;
    CHECK_EQ(ee_write(&ee, 0x1234, &v, 1), EE_OK);
    CHECK_EQ(chip.mem[0x1234], 0x5A);          /* big-endian address! */
    CHECK_EQ(ee_read(&ee, 0x1234, &r, 1), EE_OK);
    CHECK_EQ(r, 0x5A);
}

static void test_read_erased(void)
{
    setup();
    uint8_t buf[4] = {0};
    CHECK_EQ(ee_read(&ee, 0, buf, 4), EE_OK);
    CHECK_EQ(buf[0], 0xFF);
    CHECK_EQ(buf[3], 0xFF);
}

static void test_write_across_page_boundary(void)
{
    setup();
    uint8_t data[10], back[10];
    for (int i = 0; i < 10; i++)
        data[i] = (uint8_t)(0xA0 + i);
    CHECK_EQ(ee_write(&ee, 60, data, 10), EE_OK);   /* 60..63 in page 0, 64..69 in page 1 */
    CHECK_EQ(chip.page_writes, 2);
    CHECK_EQ(chip.mem[0], 0xFF);                     /* nothing wrapped to the page start */
    CHECK_EQ(ee_read(&ee, 60, back, 10), EE_OK);
    CHECK(memcmp(data, back, 10) == 0);
}

static void test_big_write(void)
{
    setup();
    static uint8_t data[300], back[300];
    for (int i = 0; i < 300; i++)
        data[i] = (uint8_t)(i * 7);
    CHECK_EQ(ee_write(&ee, 0x01F0, data, sizeof data), EE_OK);
    CHECK_EQ(chip.page_writes, 6);                   /* 16 + 64*4 + 28: why 6? */
    CHECK_EQ(ee_read(&ee, 0x01F0, back, sizeof back), EE_OK);
    CHECK(memcmp(data, back, sizeof data) == 0);
}

static void test_uses_ack_polling(void)
{
    setup();
    static uint8_t data[640];
    memset(data, 0x11, sizeof data);
    uint64_t t0 = chip.now_us;
    CHECK_EQ(ee_write(&ee, 0, data, sizeof data), EE_OK);   /* 10 pages */
    uint64_t elapsed = chip.now_us - t0;
    CHECK(chip.nacks > 0);                    /* you polled */
    CHECK(elapsed < 100000);                  /* ~6 ms transfer + ~3 ms cycle per page: no fixed 5 ms sleeps */
}

static void test_range(void)
{
    setup();
    uint8_t b[2] = {0};
    CHECK_EQ(ee_read(&ee, 0x7FFF, b, 1), EE_OK);
    CHECK_EQ(ee_read(&ee, 0x7FFF, b, 2), EE_ERR_RANGE);
    CHECK_EQ(ee_write(&ee, 0x7FFF, b, 2), EE_ERR_RANGE);
    CHECK_EQ(chip.transfers, 2);              /* only the valid read (address write + read): range errors never touch the bus */
}

static void test_wrong_address_is_bus_error(void)
{
    setup();
    eeprom_t wrong;
    ee_init(&wrong, &bus, 0x51);
    uint8_t b;
    CHECK_EQ(ee_read(&wrong, 0, &b, 1), EE_ERR_BUS);
}

int main(void)
{
    RUN(test_single_byte);
    RUN(test_read_erased);
    RUN(test_write_across_page_boundary);
    RUN(test_big_write);
    RUN(test_uses_ack_polling);
    RUN(test_range);
    RUN(test_wrong_address_is_bus_error);
    return TEST_REPORT();
}
