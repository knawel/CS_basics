/*
 * logstore.h: a power-loss-safe circular log of measurements in EEPROM. (API given.)
 *
 * On-EEPROM record format: 16 bytes, all fields LITTLE-endian, written with
 * store_le32-style code (NOT memcpy of a struct: why? lesson 02 + 03):
 *
 *   offset  0..3   seq       uint32  increases by 1 per record, never reused
 *   offset  4..7   time_ms   uint32
 *   offset  8..11  value     int32
 *   offset 12..13  reserved  0x0000
 *   offset 14..15  crc       CRC-16/CCITT-FALSE over bytes 0..13
 *
 * Slots are 16 bytes, so 4 records fit exactly in one 64-byte EEPROM page and
 * a record never straddles a page. If power fails mid-write, that record's CRC is
 * wrong and log_open() ignores it.
 */
#ifndef LOGSTORE_H
#define LOGSTORE_H

#include "eeprom_24lc256.h"

#define LOG_RECORD_SIZE 16u
#define LOG_ERR_ARG   (-20)
#define LOG_ERR_EMPTY (-21)

typedef struct {
    uint32_t seq;
    uint32_t time_ms;
    int32_t  value;
} log_entry_t;

typedef struct {
    eeprom_t *ee;
    uint16_t  base;        /* first byte of the log area (multiple of 16) */
    uint16_t  n_slots;
    uint16_t  next_slot;   /* where the next record goes */
    uint16_t  count;       /* valid records, at most n_slots */
    uint32_t  next_seq;
} logstore_t;

/* CRC-16/CCITT-FALSE: poly 0x1021, init 0xFFFF, no reflection, no final XOR.
 * Check value: crc16_ccitt("123456789", 9) == 0x29B1 */
uint16_t crc16_ccitt(const uint8_t *data, size_t len);

/* Scan all slots: find the valid record with the highest seq, and resume after it. */
int log_open(logstore_t *log, eeprom_t *ee, uint16_t base, uint16_t n_slots);

int log_append(logstore_t *log, uint32_t time_ms, int32_t value);

/* i = 0 is the OLDEST valid record, i = count - 1 the newest. */
int log_get(logstore_t *log, uint16_t i, log_entry_t *out);

#endif
