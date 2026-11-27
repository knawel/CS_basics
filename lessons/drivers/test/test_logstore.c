#include <string.h>
#include "fake_24lc256.h"
#include "logstore.h"
#include "test.h"

static fake_ee_t chip;
static i2c_bus_t bus;
static eeprom_t ee;

#define BASE 0x0100u

static void setup(void)
{
    fake_ee_attach(&chip, &bus, EE_ADDR_BASE);
    ee_init(&ee, &bus, EE_ADDR_BASE);
}

static void test_crc(void)
{
    CHECK_EQ(crc16_ccitt((const uint8_t *)"123456789", 9), 0x29B1);
    CHECK_EQ(crc16_ccitt(NULL, 0), 0xFFFF);
}

static void test_open_empty(void)
{
    setup();
    logstore_t log;
    CHECK_EQ(log_open(&log, &ee, BASE, 8), EE_OK);
    CHECK_EQ(log.count, 0);
    CHECK_EQ(log.next_seq, 0);
    log_entry_t e;
    CHECK_EQ(log_get(&log, 0, &e), LOG_ERR_EMPTY);
}

static void test_bad_args(void)
{
    setup();
    logstore_t log;
    CHECK_EQ(log_open(&log, &ee, 0x0101, 8), LOG_ERR_ARG);        /* not 16-aligned */
    CHECK_EQ(log_open(&log, &ee, 0x7FF0, 2), LOG_ERR_ARG);        /* runs past the end */
    CHECK_EQ(log_open(&log, &ee, 0, 0), LOG_ERR_ARG);
}

static void test_record_layout(void)
{
    setup();
    logstore_t log;
    log_open(&log, &ee, BASE, 8);
    CHECK_EQ(log_append(&log, 0xA1B2C3D4u, -2), EE_OK);
    const uint8_t *r = &chip.mem[BASE];
    CHECK_EQ(r[0], 0x00);                         /* seq 0 */
    CHECK_EQ(r[4], 0xD4);                         /* time, little-endian */
    CHECK_EQ(r[7], 0xA1);
    CHECK_EQ(r[8], 0xFE);                         /* -2 = 0xFFFFFFFE */
    CHECK_EQ(r[11], 0xFF);
    CHECK_EQ(r[12], 0x00);
    uint16_t crc = crc16_ccitt(r, 14);
    CHECK_EQ(r[14], crc & 0xFF);
    CHECK_EQ(r[15], crc >> 8);
}

static void test_append_and_get(void)
{
    setup();
    logstore_t log;
    log_open(&log, &ee, BASE, 8);
    for (int i = 0; i < 3; i++)
        CHECK_EQ(log_append(&log, (uint32_t)(1000 * i), i * 10), EE_OK);
    CHECK_EQ(log.count, 3);
    log_entry_t e;
    CHECK_EQ(log_get(&log, 0, &e), EE_OK);
    CHECK_EQ(e.seq, 0);
    CHECK_EQ(log_get(&log, 2, &e), EE_OK);
    CHECK_EQ(e.value, 20);
    CHECK_EQ(e.time_ms, 2000);
    CHECK_EQ(log_get(&log, 3, &e), LOG_ERR_EMPTY);
}

static void test_wrap_and_reopen(void)
{
    setup();
    logstore_t log;
    log_open(&log, &ee, BASE, 8);
    for (int i = 0; i < 20; i++)
        log_append(&log, (uint32_t)i, i);
    CHECK_EQ(log.count, 8);
    log_entry_t e;
    log_get(&log, 0, &e);
    CHECK_EQ(e.seq, 12);                         /* oldest surviving */
    log_get(&log, 7, &e);
    CHECK_EQ(e.seq, 19);

    logstore_t again;                            /* "reboot" */
    CHECK_EQ(log_open(&again, &ee, BASE, 8), EE_OK);
    CHECK_EQ(again.count, 8);
    CHECK_EQ(again.next_seq, 20);
    log_get(&again, 0, &e);
    CHECK_EQ(e.seq, 12);
    CHECK_EQ(chip.mem[BASE + 8 * 16], 0xFF);     /* never wrote outside the area */
}

static void test_torn_write_is_ignored(void)
{
    setup();
    logstore_t log;
    log_open(&log, &ee, BASE, 8);
    for (int i = 0; i < 5; i++)
        log_append(&log, 0, i);
    chip.mem[BASE + 4 * 16 + 9] ^= 0x40;         /* power failed while writing seq 4 */

    logstore_t again;
    log_open(&again, &ee, BASE, 8);
    CHECK_EQ(again.count, 4);
    CHECK_EQ(again.next_seq, 4);
    log_entry_t e;
    log_get(&again, 3, &e);
    CHECK_EQ(e.seq, 3);
    log_append(&again, 0, 99);                   /* overwrites the torn slot */
    log_get(&again, 4, &e);
    CHECK_EQ(e.seq, 4);
    CHECK_EQ(e.value, 99);
}

int main(void)
{
    RUN(test_crc);
    RUN(test_open_empty);
    RUN(test_bad_args);
    RUN(test_record_layout);
    RUN(test_append_and_get);
    RUN(test_wrap_and_reopen);
    RUN(test_torn_write_is_ignored);
    return TEST_REPORT();
}
