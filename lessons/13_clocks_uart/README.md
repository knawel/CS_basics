# 13: Clocks and UART: your chip learns to talk 🧑‍💻

## Goal

Run the chip from an **accurate clock** you chose, write a **UART driver**
for the ARM PL011, and build your own **`printf`**. Afterwards every lesson has a
text console, which is a huge debugging upgrade over LED blink codes.

## Background

### Clocks

After reset, the RP2350 runs from its **ROSC**, an on-chip ring oscillator.
It needs no parts, but its frequency drifts with temperature and voltage by
tens of percent, which is useless for a UART (it needs about ±2 % accuracy).
The Pico 2 board has a **12 MHz crystal** (XOSC), accurate to about 0.003 %.

```
            ┌───────────── glitchless mux ─────────────┐
 ROSC ──┐   │                                          │
 XOSC ──┼──►│ clk_ref ──► clk_sys ──► CPU, buses, SysTick, DWT
        │   │                └──► clk_peri ──► UART, SPI   (OFF after reset!)
 PLL_SYS ─────────────────►─┘   (lesson 13 stretch: 150 MHz)
```

### UART (PL011)

- **8N1:** a start bit, 8 data bits (LSB first), no parity, 1 stop bit.
- **Baud divisor:** `clk_peri / (16 × baud)`, as a 16.6 fixed-point number
  (`IBRD` + `FBRD`/64). 12 MHz / (16 × 115200) = 6.51 → IBRD 6, FBRD 33 (rounded).
- **FIFOs:** 32 bytes for TX and for RX. `UARTFR.TXFF` = TX FIFO full,
  `UARTFR.RXFE` = RX FIFO empty.

### Wiring

The UART pins of the debug probe from lesson 11: probe GP4 → Pico 2 GP1 (RX),
probe GP5 ← Pico 2 GP0 (TX), common GND. The probe shows up as a USB serial port:

```sh
ls /dev/tty.usbmodem*          # macOS
ls /dev/ttyACM*                # Linux
tio -b 115200 /dev/tty.usbmodemXXXX
```

## Tasks

1. **Host first:** `make test`. Implement `vformat` (`TODO(10)`) and
   `uart_baud_divisors` (`TODO(7)`) until all host tests pass. No hardware needed yet.
   (It needs your `../common/rp2350/rp2350.h` and `gpio.h` from lesson 10 to compile.)
2. **Registers:** `TODO(1)` and `TODO(6)`: add the XOSC, CLOCKS and UART0 registers to your `rp2350.h`.
3. **Clocks:** `TODO(2)`–`TODO(5)`. Check them in GDB before touching the UART:
   `p/x *(uint32_t*)<CLK_SYS_SELECTED>`.
4. **UART:** `TODO(8)`, `TODO(9)`. `make flash`, open `tio`, and you should see the banner.
   Type characters and watch them echoed in hex.
5. **Prove the clock:** the "alive" line should appear exactly once per second. Time
   60 of them against your phone's stopwatch. Then *comment out `clocks_init()`*
   (UART on ROSC; adjust the baud maths to a guess) and see what happens to the text.
6. **Move into the mini-SDK:** copy `clocks.*`, `uart.*` and `print.*` to
   `../common/rp2350/`. Later lessons add them to `RP_SRCS`.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why does a UART need an accurate clock, but SPI and I2C don't? (Hint: who sends the clock?)
2. ⭐ What baud rate do you *actually* get with IBRD=6, FBRD=33 at 12 MHz? What's the error in %? How much error can 8N1 tolerate?
3. Why must the PL011 `LCR_H` be written *after* `IBRD`/`FBRD`?
4. `CTRL.ENABLE` for the XOSC isn't one bit but a 12-bit magic value (`0xFAB`). Why would a chip designer do that?
5. Why is `uart_puts` converting `\n` to `\r\n`? What happens in `tio` without it?
6. `vformat` has no float support. What would `%f` pull in, and how much flash would it cost? (Try it: link a host `snprintf("%f")` for ARM with `--specs=nano.specs` and compare `size`.)
7. ⭐ Why is `REG(DWT_CYCCNT) - last >= clocks_sys_hz()` correct even when CYCCNT wraps around (every ~6 minutes at 12 MHz)? It's the same arithmetic as lesson 05's ring buffer.
8. ⭐ `uart_putc` blocks when the FIFO is full. At 115200 baud, how long does printing an 80-character line take? Why does that matter inside an interrupt handler (lesson 14)?

## Stretch

- **PLL to 150 MHz:** configure `PLL_SYS` (datasheet: "PLL"; a valid setting is REFDIV=1, FBDIV=125, POSTDIV1=5, POSTDIV2=2 → 12 × 125 / 10 = 150 MHz). Switch clk_sys to it via the AUX mux. Re-measure `asm_delay_cycles` from lesson 12.
- A `hexdump(const void *p, size_t n)` built on `uprintf`. Dump your vector table.
- A line editor: read characters into a buffer until `\r`, handle backspace.

<details><summary>Hint: baud rounding</summary>

`div = 8 * clk / baud + 1` is the divisor in units of 1/128, plus one half-unit. Then
`ibrd = div >> 7` and `fbrd = (div & 0x7f) >> 1`. Work through 12 MHz / 115200 by hand.
</details>

<details><summary>Hint: %d with INT_MIN</summary>

Convert to unsigned **before** negating: `unsigned v = 0u - (unsigned)x;`. Unsigned arithmetic wraps by definition, so there's no UB.
</details>
