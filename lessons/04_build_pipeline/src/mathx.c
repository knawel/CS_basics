#include "mathx.h"

uint32_t mathx_calls;                       /* DEFINITION */

static uint32_t rotl(uint32_t x, unsigned n)  /* file-private helper */
{
    return (x << n) | (x >> ((32 - n) & 31));
}

int32_t clamp(int32_t v, int32_t lo, int32_t hi)
{
    mathx_calls++;
    return v < lo ? lo : v > hi ? hi : v;
}

uint32_t checksum(const uint8_t *data, uint32_t len)
{
    mathx_calls++;
    uint32_t h = 0x811C9DC5u;
    for (uint32_t i = 0; i < len; i++)
        h = rotl(h ^ data[i], 5) * 0x01000193u;
    return h;
}
