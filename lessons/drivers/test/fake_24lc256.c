#include "fake_24lc256.h"
#include <string.h>

static void tick(fake_ee_t *f, size_t bytes) { f->now_us += (bytes + 1) * 90u; f->transfers++; }

static int fwrite_(i2c_bus_t *bus, uint8_t addr, const uint8_t *src, size_t len, bool nostop)
{
    fake_ee_t *f = bus->ctx;
    (void)nostop;
    tick(f, len);
    if (addr != f->addr || f->now_us < f->busy_until_us || len == 0) {
        f->nacks++;
        return I2C_ERR_NACK;
    }
    if (len == 1)                          /* only the high address byte: pointer half-set */
        return (int)len;
    f->ptr = (uint16_t)(((src[0] & 0x7Fu) << 8) | src[1]);
    if (len > 2) {                         /* page write: wraps inside the page */
        uint16_t base = f->ptr & (uint16_t)~63u;
        uint16_t off = f->ptr & 63u;
        for (size_t i = 2; i < len; i++) {
            f->mem[base | off] = src[i];
            off = (off + 1) & 63u;
        }
        f->ptr = base | off;
        f->busy_until_us = f->now_us + f->write_cycle_us;
        f->page_writes++;
    }
    return (int)len;
}

static int fread_(i2c_bus_t *bus, uint8_t addr, uint8_t *dst, size_t len, bool nostop)
{
    fake_ee_t *f = bus->ctx;
    (void)nostop;
    tick(f, len);
    if (addr != f->addr || f->now_us < f->busy_until_us || len == 0) {
        f->nacks++;
        return I2C_ERR_NACK;
    }
    for (size_t i = 0; i < len; i++) {
        dst[i] = f->mem[f->ptr];
        f->ptr = (f->ptr + 1) & 0x7FFFu;
    }
    return (int)len;
}

static void fsleep(i2c_bus_t *bus, uint32_t us) { ((fake_ee_t *)bus->ctx)->now_us += us; }

void fake_ee_attach(fake_ee_t *f, i2c_bus_t *bus, uint8_t addr)
{
    memset(f, 0, sizeof *f);
    memset(f->mem, 0xFF, sizeof f->mem);
    f->addr = addr;
    f->write_cycle_us = 3000;
    bus->write = fwrite_;
    bus->read = fread_;
    bus->sleep_us = fsleep;
    bus->ctx = f;
}
