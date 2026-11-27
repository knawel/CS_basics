/*
 * eeprom_24lc256.h: driver API for the Microchip 24LC256 (32 KB I2C EEPROM). (Given; you write the .c)
 * Datasheet facts you need: docs/hardware.md §3.
 */
#ifndef EEPROM_24LC256_H
#define EEPROM_24LC256_H

#include "i2c_bus.h"

#define EE_SIZE       32768u
#define EE_PAGE_SIZE  64u
#define EE_ADDR_BASE  0x50u        /* A2..A0 = 000 */

#define EE_OK          0
#define EE_ERR_RANGE (-10)         /* mem + len beyond the chip */
#define EE_ERR_BUS   (-11)         /* NACK where none was expected */
#define EE_ERR_TIMEOUT (-12)       /* still busy after the max write time */

typedef struct {
    i2c_bus_t *bus;
    uint8_t    addr;
} eeprom_t;

void ee_init(eeprom_t *ee, i2c_bus_t *bus, uint8_t addr);

/* Random/sequential read of len bytes starting at mem. */
int  ee_read(eeprom_t *ee, uint16_t mem, void *dst, size_t len);

/* Write any number of bytes. Must split at 64-byte PAGE boundaries and wait
 * for each internal write cycle with ACK POLLING (not a fixed 5 ms sleep). */
int  ee_write(eeprom_t *ee, uint16_t mem, const void *src, size_t len);

/* Poll until the chip ACKs again (write cycle finished), at most ~10 ms. */
int  ee_wait_ready(eeprom_t *ee);

#endif
