/*
 * ssd1306.h: 128x64 monochrome OLED over I2C, plus a small graphics library. (API given.)
 *
 * Framebuffer layout = the controller's GDDRAM layout ("page" addressing):
 *   8 pages of 8 pixel rows each. Byte fb[page * 128 + x] holds column x of that
 *   page; bit 0 is the TOP row of the page.     pixel (x, y) → fb[(y / 8) * 128 + x], bit (y % 8)
 */
#ifndef SSD1306_DRIVER_H
#define SSD1306_DRIVER_H

#include "i2c_bus.h"

#define SSD1306_W     128
#define SSD1306_H     64
#define SSD1306_ADDR  0x3Cu

typedef struct {
    i2c_bus_t *bus;
    uint8_t    addr;
    uint8_t    fb[SSD1306_W * SSD1306_H / 8];
} ssd1306_t;

/* Send the init sequence (display off, charge pump on, horizontal addressing, display on).
 * Returns I2C_OK or a bus error. */
int  ssd1306_init(ssd1306_t *d, i2c_bus_t *bus, uint8_t addr);

/* Send the whole framebuffer: set the column window 0..127 and page window 0..7,
 * then the 1024 data bytes (control byte 0x40 first). */
int  ssd1306_flush(ssd1306_t *d);

/* ---- drawing into the framebuffer (no I2C traffic) ---- */
void gfx_clear(ssd1306_t *d);
void gfx_pixel(ssd1306_t *d, int x, int y, bool on);     /* out-of-range: silently ignored */
bool gfx_get_pixel(const ssd1306_t *d, int x, int y);
void gfx_hline(ssd1306_t *d, int x, int y, int w);
void gfx_line(ssd1306_t *d, int x0, int y0, int x1, int y1);  /* Bresenham, any direction */
void gfx_rect(ssd1306_t *d, int x, int y, int w, int h, bool fill);
int  gfx_char(ssd1306_t *d, int x, int y, char c);       /* 5x7 glyph; returns advance (6) */
void gfx_text(ssd1306_t *d, int x, int y, const char *s);

#endif /* SSD1306_DRIVER_H */
