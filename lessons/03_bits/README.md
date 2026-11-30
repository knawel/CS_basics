# 03: Bits: masks, fields, endianness 🧑‍💻

## Goal

Hardware is configured through **registers**: 32-bit words where each bit or
group of bits (a *field*) means something. By the end of this lesson,
reading "bits 5:4 DRIVE" in a datasheet should translate straight into C in your head.

This lesson is **test-driven**. `test_bits.c` is complete, and `bits.c` is all
yours. Make the tests pass.

## Background

- Cheatsheet: [docs/cheatsheets/bits.md](../../docs/cheatsheets/bits.md)
- Python has unbounded integers. C has fixed-width types where overflow and
  shifts have sharp edges: `1 << 31` on a signed `int` is undefined behaviour.
- **Read-modify-write:** to change one field of a register you read the whole
  register, change only your bits, and write it all back. `field_set` is exactly
  that operation.
- **Endianness:** a `uint32_t` sits in memory as 4 bytes. *Little-endian* (your
  laptop, the RP2350, the ESP32) stores the least significant byte first. Wire
  protocols and many chips (the 24LC256 address!) use *big-endian*. Building
  integers from bytes with shifts, as in `load_be16`, works the same on any CPU.

## Tasks

1. `make test`: watch everything fail.
2. Implement `bits.c` group by group, re-running the tests each time.
3. `make asan && ./build/asan/test_bits`: UBSan must report nothing. If it does,
   you have a shift bug that the normal build hid.
4. `pad_configure()` uses a **real RP2350 register layout**. Look it up in the
   RP2350 datasheet ("Pads" chapter, `PADS_BANK0: GPIO0`) and check the bit
   table in `bits.h` against it. You'll write exactly this register in lesson 10.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. Decode the pad reset value `0x116` field by field. In what state is a pin after reset, and why would a chip designer choose that state?
2. ⭐ Why is `1 << 31` UB but `1u << 31` fine? What about `1u << 32`?
3. ⭐ `field_mask(32)`: why can't you just write `(1u << w) - 1`?
4. ⭐ Explain why `x & (x - 1)` clears the lowest set bit, with a worked binary example.
5. `load_le32` built with shifts and `memcpy` into a `uint32_t` give the same answer on your laptop. When would they differ?
6. ⭐ Why not just cast: `*(uint32_t *)p`? (Two reasons: alignment, and "strict aliasing".)
7. Why does the 74HC595 need `reverse8`? (Look at the order the bits come out: QA..QH.)

## Stretch

- `reverse8` without a loop: swap nibbles, then pairs, then single bits (three lines).
- Write `popcount32` the "SWAR" way (look up "Hacker's Delight popcount"). Compile both with `-O2 -S` for the Cortex-M33 and compare. Then compile `__builtin_popcount` for `-mcpu=cortex-m33` and for x86-64 with `-mpopcnt`.
- Generic macros: `#define FIELD_PREP(mask, v) (((v) << __builtin_ctz(mask)) & (mask))`, as Linux does. Why is a mask-based API nicer than lsb/width?

<details><summary>Hint: field_set</summary>

```
mask  = field_mask(width) << lsb
x     = (x & ~mask) | ((value << lsb) & mask)
```
</details>
