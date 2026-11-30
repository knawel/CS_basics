# 03 notes: Bits: masks, fields, endianness

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. Decode the pad reset value `0x116` field by field. In what state is a pin after reset, and why would a chip designer choose that state?
   - 

2. ⭐ Why is `1 << 31` UB but `1u << 31` fine? What about `1u << 32`?
   - 

3. ⭐ `field_mask(32)`: why can't you just write `(1u << w) - 1`?
   - 

4. ⭐ Explain why `x & (x - 1)` clears the lowest set bit, with a worked binary example.
   - 

5. `load_le32` built with shifts and `memcpy` into a `uint32_t` give the same answer on your laptop. When would they differ?
   - 

6. ⭐ Why not just cast: `*(uint32_t *)p`? (Two reasons: alignment, and "strict aliasing".)
   - 

7. Why does the 74HC595 need `reverse8`? (Look at the order the bits come out: QA..QH.)
   -
