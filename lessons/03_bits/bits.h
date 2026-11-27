/*
 * bits.h: the bit toolbox you'll use in every later lesson.
 * All bit numbers count from 0 = least significant bit.
 */
#ifndef BITS_H
#define BITS_H

#include <stdbool.h>
#include <stdint.h>

/* ---- single bits ---- */
uint32_t bit_set(uint32_t x, unsigned n);
uint32_t bit_clear(uint32_t x, unsigned n);
uint32_t bit_toggle(uint32_t x, unsigned n);
bool     bit_test(uint32_t x, unsigned n);

/* ---- fields: `width` bits starting at bit `lsb` ---- */
uint32_t field_mask(unsigned width);                         /* width 0..32 */
uint32_t field_get(uint32_t x, unsigned lsb, unsigned width);
uint32_t field_set(uint32_t x, unsigned lsb, unsigned width, uint32_t value); /* extra bits of value are ignored */

/* ---- counting ---- */
bool     is_pow2(uint32_t x);
unsigned popcount32(uint32_t x);        /* number of 1 bits; no builtins! */
int      lowest_set_bit(uint32_t x);    /* index, or -1 if x == 0 */

/* ---- reordering ---- */
uint8_t  reverse8(uint8_t b);           /* 0b00000001 -> 0b10000000 (needed for the 74HC595) */
uint32_t bswap32(uint32_t x);           /* 0x11223344 -> 0x44332211 */

/* ---- byte streams <-> integers (protocols, EEPROM) ---- */
uint16_t load_be16(const uint8_t *p);   /* big-endian: p[0] is the MOST significant byte */
void     store_be16(uint8_t *p, uint16_t v);
uint32_t load_le32(const uint8_t *p);   /* little-endian: p[0] is the LEAST significant byte */
void     store_le32(uint8_t *p, uint32_t v);

/* ---- a real register: RP2350 PADS_BANK0 GPIOn (datasheet, "Pads" chapter) ----
 *   bit 8     ISO       pad isolation (must be CLEARED to use the pin)
 *   bit 7     OD        output disable
 *   bit 6     IE        input enable
 *   bits 5:4  DRIVE     0=2mA 1=4mA 2=8mA 3=12mA
 *   bit 3     PUE       pull-up enable
 *   bit 2     PDE       pull-down enable
 *   bit 1     SCHMITT
 *   bit 0     SLEWFAST
 */
typedef enum { PULL_NONE, PULL_UP, PULL_DOWN } pull_t;
typedef enum { DRIVE_2MA = 0, DRIVE_4MA, DRIVE_8MA, DRIVE_12MA } drive_t;

/* Return `old` changed so the pad is: not isolated, output enabled, input
 * enabled, with the given drive strength and pull. All other bits stay as they were. */
uint32_t pad_configure(uint32_t old, drive_t drive, pull_t pull);

#endif
