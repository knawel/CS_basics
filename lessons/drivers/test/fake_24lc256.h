/*
 * A software model of a 24LC256 behind an i2c_bus_t. (Given: this is "the hardware".)
 * Faithful to the datasheet where it matters for a driver:
 *   - 2-byte big-endian address, internal address pointer, sequential reads wrap at 32 KB
 *   - page writes WRAP INSIDE the 64-byte page (bytes past the page end land at its start!)
 *   - after a write the chip is busy for a write cycle and NACKs everything
 *   - virtual time: each transfer costs ~(bytes+1)*90 us at 100 kHz; sleep_us advances time
 */
#ifndef FAKE_24LC256_H
#define FAKE_24LC256_H
#include "i2c_bus.h"

typedef struct {
    uint8_t  mem[32768];
    uint8_t  addr;
    uint16_t ptr;
    uint64_t now_us;          /* virtual clock */
    uint64_t busy_until_us;
    uint32_t write_cycle_us;  /* default 3000 (datasheet max 5000) */
    unsigned page_writes;
    unsigned nacks;
    unsigned transfers;
} fake_ee_t;

/* Wires `bus` to the fake. The memory starts as 0xFF (erased EEPROM). */
void fake_ee_attach(fake_ee_t *f, i2c_bus_t *bus, uint8_t addr);

#endif
