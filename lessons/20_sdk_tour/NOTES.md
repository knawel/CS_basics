# 20 notes: SDK tour: what the Pico SDK does for you

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Findings
1. Startup (`crt0.S` vs your `startup.c`):
2. Before `main`, and `clk_sys`:
3. Clocks:
4. GPIO:
5. Register structs vs offsets:
6. Size, 3 largest contributors:
7. RP2040 vs RP2350 diff:
8. Binary info:

## Questions

1. ⭐ Name three things the SDK does at startup that your Phase 2 code didn't do.
   - 

2. ⭐ When would you still *not* use the SDK? (Think: bootloader, size, certification, learning.)
   - 

3. The SDK's `printf` is not newlib's. Why did they write their own? (`pico_printf`)
   -
