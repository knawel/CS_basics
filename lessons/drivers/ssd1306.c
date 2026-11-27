/* ssd1306.c: YOUR driver + graphics. Tests: make test. Datasheet: docs/datasheets.md (SSD1306). */
#include "ssd1306.h"
#include <string.h>
#include "font5x7.h"

/* Control bytes: every I2C transfer starts with one of these. */
#define CTRL_CMD  0x00u
#define CTRL_DATA 0x40u

int ssd1306_init(ssd1306_t *d, i2c_bus_t *bus, uint8_t addr)
{
    d->bus = bus;
    d->addr = addr;
    memset(d->fb, 0, sizeof d->fb);
    /* TODO(1): send the init commands in one transfer: {CTRL_CMD, cmd, cmd, ...}.
     * Minimum: 0xAE (off), 0x8D 0x14 (charge pump on), 0x20 0x00 (horizontal addressing), 0xAF (on).
     * Look up and add: 0xA1 / 0xC8 (flip the image if yours is upside down), 0x81 (contrast). */
    return I2C_ERR_NACK;
}

int ssd1306_flush(ssd1306_t *d)
{
    /* TODO(2): commands 0x21 0 127 (columns) and 0x22 0 7 (pages), then the data.
     * The data transfer is 1 control byte + 1024 bytes: build it in a buffer, or
     * send it in 16 chunks of 64 (each chunk is its own transfer starting with 0x40). */
    (void)d;
    return I2C_ERR_NACK;
}

void gfx_clear(ssd1306_t *d) { memset(d->fb, 0, sizeof d->fb); }

void gfx_pixel(ssd1306_t *d, int x, int y, bool on)
{
    /* TODO(3): clip, then set or clear the bit (lesson 03!) */
    (void)d; (void)x; (void)y; (void)on;
}

bool gfx_get_pixel(const ssd1306_t *d, int x, int y)
{
    /* TODO(3) */
    (void)d; (void)x; (void)y;
    return false;
}

void gfx_hline(ssd1306_t *d, int x, int y, int w)
{
    for (int i = 0; i < w; i++)
        gfx_pixel(d, x + i, y, true);
}

void gfx_line(ssd1306_t *d, int x0, int y0, int x1, int y1)
{
    /* TODO(4): Bresenham's line algorithm, integers only, all 8 octants. */
    (void)d; (void)x0; (void)y0; (void)x1; (void)y1;
}

void gfx_rect(ssd1306_t *d, int x, int y, int w, int h, bool fill)
{
    /* TODO(5) */
    (void)d; (void)x; (void)y; (void)w; (void)h; (void)fill;
}

int gfx_char(ssd1306_t *d, int x, int y, char c)
{
    /* TODO(6): characters outside FONT_FIRST..FONT_LAST draw as '?'. Return the advance: 5 + 1 spacing. */
    (void)d; (void)x; (void)y; (void)c; (void)font5x7;
    return 6;
}

void gfx_text(ssd1306_t *d, int x, int y, const char *s)
{
    while (*s)
        x += gfx_char(d, x, y, *s++);
}
