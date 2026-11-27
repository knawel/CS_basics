# Bit manipulation cheatsheet

| Goal | C |
|---|---|
| set bit n | `x \|= (1u << n)` |
| clear bit n | `x &= ~(1u << n)` |
| toggle bit n | `x ^= (1u << n)` |
| test bit n | `(x >> n) & 1u` or `(x & (1u << n)) != 0` |
| mask of w ones | `(w == 32) ? 0xFFFFFFFFu : ((1u << w) - 1u)` |
| extract field [lsb, lsb+w) | `(x >> lsb) & mask(w)` |
| insert field | `x = (x & ~(mask(w) << lsb)) \| ((v & mask(w)) << lsb)` |
| lowest set bit | `x & -x` |
| clear lowest set bit | `x & (x - 1)` |
| power of two? | `x && !(x & (x - 1))` |
| round up to multiple of 2^k | `(x + (1u<<k) - 1) & ~((1u<<k) - 1)` |

**Pitfalls**
- `1 << 31` is **undefined behaviour** (it overflows a signed int). Write `1u << 31`.
- Shifting by >= the width of the type is UB: `x << 32` on a `uint32_t`.
- `~` on a `uint8_t` promotes to `int` first: `(uint8_t)~x` if you mean 8 bits.
- Right-shifting a negative signed number is implementation-defined. Use unsigned for bit work.
- Endianness: the RP2350, ESP32 and your laptop are all **little-endian**; network protocols and the 24LC256 address bytes are **big-endian**.
