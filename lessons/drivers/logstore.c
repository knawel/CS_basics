/* logstore.c: YOUR implementation. Tests: make test (test_logstore). */
#include "logstore.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    /* TODO(1): bitwise CRC. For each byte: crc ^= byte << 8; then 8 times:
     * if the top bit is set, crc = (crc << 1) ^ 0x1021, else crc <<= 1. Keep it 16 bits. */
    (void)data; (void)len;
    return 0;
}

int log_open(logstore_t *log, eeprom_t *ee, uint16_t base, uint16_t n_slots)
{
    /* TODO(2): validate arguments (base % 16, the area fits in EE_SIZE, n_slots > 0).
     * Read every slot; a slot is valid if its CRC matches. Track the highest seq and its slot.
     * Then: next_seq = highest + 1 (or 0 if none), next_slot = the slot after it,
     *       count = number of valid slots. (Assume all valid records are from one run of this log.) */
    (void)log; (void)ee; (void)base; (void)n_slots;
    return LOG_ERR_ARG;
}

int log_append(logstore_t *log, uint32_t time_ms, int32_t value)
{
    /* TODO(3): serialise into 16 bytes, CRC, ee_write, advance next_slot/next_seq/count. */
    (void)log; (void)time_ms; (void)value;
    return LOG_ERR_ARG;
}

int log_get(logstore_t *log, uint16_t i, log_entry_t *out)
{
    /* TODO(4): the oldest record is at next_slot - count (mod n_slots). Read it back
     * and deserialise. If its CRC is bad, return EE_ERR_BUS (or a new error code of yours). */
    (void)log; (void)i; (void)out;
    return LOG_ERR_EMPTY;
}
