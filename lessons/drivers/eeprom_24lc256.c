/* eeprom_24lc256.c: YOUR driver. Tests: cd lessons/drivers && make test */
#include "eeprom_24lc256.h"

void ee_init(eeprom_t *ee, i2c_bus_t *bus, uint8_t addr)
{
    ee->bus = bus;
    ee->addr = addr;
}

int ee_wait_ready(eeprom_t *ee)
{
    /* TODO(1): ACK polling. Repeatedly write the 2 address bytes (any address) until
     * the chip ACKs. Sleep a little between polls (100 us). Give up after ~10 ms → EE_ERR_TIMEOUT. */
    (void)ee;
    return EE_OK;
}

int ee_read(eeprom_t *ee, uint16_t mem, void *dst, size_t len)
{
    /* TODO(2): range check; write the 2-byte address (big-endian! lesson 03) with
     * nostop = true, then read len bytes. Map bus errors to EE_ERR_BUS. */
    (void)ee; (void)mem; (void)dst; (void)len;
    return EE_ERR_BUS;
}

int ee_write(eeprom_t *ee, uint16_t mem, const void *src, size_t len)
{
    /* TODO(3): range check. Then loop: chunk = bytes left in the current page
     * (64 - mem % 64), capped by what's left to write. Build [addr_hi, addr_lo,
     * data...] in a local buffer, write it in ONE bus transfer, then ee_wait_ready(). */
    (void)ee; (void)mem; (void)src; (void)len;
    return EE_ERR_BUS;
}
