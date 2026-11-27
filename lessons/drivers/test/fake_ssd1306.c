#include "fake_ssd1306.h"
#include <string.h>

static int nargs(uint8_t cmd)
{
    switch (cmd) {
    case 0x21: case 0x22: return 2;
    case 0x20: case 0x81: case 0x8D: case 0xA8: case 0xD3: case 0xD5:
    case 0xD9: case 0xDA: case 0xDB: return 1;
    default: return 0;
    }
}

static void command(fake_oled_t *f, const uint8_t *c)
{
    switch (c[0]) {
    case 0xAE: f->display_on = false; break;
    case 0xAF: f->display_on = true; break;
    case 0x8D: f->charge_pump = (c[1] & 0x04) != 0; break;
    case 0x20: f->addr_mode = c[1] & 3; break;
    case 0x21: f->col_start = f->col = c[1] & 127; f->col_end = c[2] & 127; break;
    case 0x22: f->page_start = f->page = c[1] & 7; f->page_end = c[2] & 7; break;
    default: break;
    }
}

static void data(fake_oled_t *f, uint8_t b)
{
    f->gddram[f->page * 128 + f->col] = b;
    f->data_bytes++;
    if (f->addr_mode == 0) {                       /* horizontal: column first, then page */
        if (++f->col > f->col_end) {
            f->col = f->col_start;
            if (++f->page > f->page_end)
                f->page = f->page_start;
        }
    } else if (f->addr_mode == 1) {                /* vertical: page first */
        if (++f->page > f->page_end) {
            f->page = f->page_start;
            if (++f->col > f->col_end)
                f->col = f->col_start;
        }
    } else {                                       /* page mode: column only */
        if (f->col < 127)
            f->col++;
    }
}

static int fwrite_(i2c_bus_t *bus, uint8_t addr, const uint8_t *src, size_t len, bool nostop)
{
    fake_oled_t *f = bus->ctx;
    (void)nostop;
    f->transfers++;
    if (addr != f->addr || len == 0)
        return I2C_ERR_NACK;
    if (src[0] == 0x40) {
        for (size_t i = 1; i < len; i++)
            data(f, src[i]);
    } else if (src[0] == 0x00) {
        for (size_t i = 1; i < len;) {
            int n = nargs(src[i]);
            if (i + (size_t)n >= len)
                break;                             /* truncated command: ignored */
            for (int k = 0; k <= n && f->cmd_count < sizeof f->cmd_log; k++)
                f->cmd_log[f->cmd_count++] = src[i + (size_t)k];
            command(f, &src[i]);
            i += (size_t)n + 1;
        }
    } else {
        return I2C_ERR_NACK;                       /* invalid control byte (Co bit etc.: not modelled) */
    }
    return (int)len;
}

static int fread_(i2c_bus_t *bus, uint8_t addr, uint8_t *dst, size_t len, bool nostop)
{
    (void)bus; (void)addr; (void)dst; (void)len; (void)nostop;
    return I2C_ERR_NACK;                           /* SSD1306 over I2C is write-only */
}

static void fsleep(i2c_bus_t *bus, uint32_t us) { (void)bus; (void)us; }

void fake_oled_attach(fake_oled_t *f, i2c_bus_t *bus, uint8_t addr)
{
    memset(f, 0, sizeof *f);
    f->addr = addr;
    f->addr_mode = 2;
    f->col_end = 127;
    f->page_end = 7;
    bus->write = fwrite_;
    bus->read = fread_;
    bus->sleep_us = fsleep;
    bus->ctx = f;
}
