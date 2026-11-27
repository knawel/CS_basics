/*
 * font5x7.h: a 5x7 font for printable ASCII (' ' .. '~').
 *
 * Each glyph is 5 bytes = 5 COLUMNS, left to right. In each byte bit 0 is the
 * top row and bit 6 the bottom row (bit 7 unused). The same orientation as the
 * SSD1306 pages, so drawing a glyph is mostly copying bytes.
 *
 * Only a few glyphs are filled in. Design the rest yourself on graph paper:
 * at least the digits, A-Z, and . : - % ° (use 0x7F for '°' if you like).
 * Stretch: write a Python script that renders a TTF font with Pillow and prints this table.
 */
#ifndef FONT5X7_H
#define FONT5X7_H
#include <stdint.h>

#define FONT_FIRST ' '
#define FONT_LAST  '~'

static const uint8_t font5x7[FONT_LAST - FONT_FIRST + 1][5] = {
    [' ' - FONT_FIRST] = {0x00, 0x00, 0x00, 0x00, 0x00},
    ['0' - FONT_FIRST] = {0x3E, 0x51, 0x49, 0x45, 0x3E},
    ['1' - FONT_FIRST] = {0x00, 0x42, 0x7F, 0x40, 0x00},
    ['A' - FONT_FIRST] = {0x7E, 0x11, 0x11, 0x11, 0x7E},
    /* TODO(font): the rest */
};

#endif
