/*
 * bits.c: implement everything. No compiler builtins (__builtin_popcount etc.).
 * Watch out: 1 << 31 is undefined behaviour. Why? Use 1u.
 * Run `make test`, and also `make asan && ./build/asan/test_bits` (UBSan catches bad shifts).
 */
#include "bits.h"

uint32_t bit_set(uint32_t x, unsigned n)    { (void)n; return x; /* TODO */ }
uint32_t bit_clear(uint32_t x, unsigned n)  { (void)n; return x; /* TODO */ }
uint32_t bit_toggle(uint32_t x, unsigned n) { (void)n; return x; /* TODO */ }
bool     bit_test(uint32_t x, unsigned n)   { (void)x; (void)n; return false; /* TODO */ }

uint32_t field_mask(unsigned width)
{
    /* TODO: careful with width == 32 */
    (void)width;
    return 0;
}

uint32_t field_get(uint32_t x, unsigned lsb, unsigned width)
{
    /* TODO */
    (void)x; (void)lsb; (void)width;
    return 0;
}

uint32_t field_set(uint32_t x, unsigned lsb, unsigned width, uint32_t value)
{
    /* TODO: clear the field, then OR in the (masked) new value */
    (void)lsb; (void)width; (void)value;
    return x;
}

bool is_pow2(uint32_t x)        { (void)x; return false; /* TODO: one line, no loop */ }
unsigned popcount32(uint32_t x) { (void)x; return 0;     /* TODO: then try the x & (x-1) trick */ }
int lowest_set_bit(uint32_t x)  { (void)x; return -1;    /* TODO */ }

uint8_t reverse8(uint8_t b)     { return b; /* TODO: loop version first, then the 3-step swap trick */ }
uint32_t bswap32(uint32_t x)    { return x; /* TODO */ }

uint16_t load_be16(const uint8_t *p)       { (void)p; return 0; /* TODO */ }
void     store_be16(uint8_t *p, uint16_t v){ (void)p; (void)v;  /* TODO */ }
uint32_t load_le32(const uint8_t *p)       { (void)p; return 0; /* TODO */ }
void     store_le32(uint8_t *p, uint32_t v){ (void)p; (void)v;  /* TODO */ }

uint32_t pad_configure(uint32_t old, drive_t drive, pull_t pull)
{
    /* TODO: use your own field_set / bit_set / bit_clear */
    (void)drive; (void)pull;
    return old;
}
