# 21: Shift register: 3 pins → 8 outputs 🧑‍💻

## Goal

Drive 8 LEDs from 3 GPIOs with a **74HC595**: first by bit-banging (your
host-tested driver from `lessons/drivers`), then with the **SPI peripheral**.
Measure the difference. Learn to read a **timing diagram**.

## Wiring

```
 Pico 2                 74HC595 (DIP-16)             LEDs
 GP19 (SER / SPI0 TX) ─ 14 SER                  15 QA ─ 330Ω ─▶|─ GND
 GP18 (SRCLK / SCK)  ─ 11 SRCLK                  1 QB ─ 330Ω ─▶|─ GND
 GP17 (RCLK)         ─ 12 RCLK                   ... QC..QH (pins 2-7) the same
 3V3                 ─ 16 VCC, 10 /SRCLR         9 QH' (unused, or → next chip's SER)
 GND                 ─  8 GND, 13 /OE
                        100 nF from pin 16 to GND, close to the chip!
 Potentiometer 10k: ends to 3V3 and GND, wiper → GP26 (ADC0)
```
Pinout and gotchas: [docs/hardware.md §4](../../docs/hardware.md).

## Build

```sh
cmake -B build -G Ninja && ninja -C build && picotool load -v -x build/app.uf2
```

## Tasks

0. **Host first:** implement `lessons/drivers/hc595.c` until `cd ../drivers && make test` passes.
1. `TODO(1)`: does the bit-bang need a delay? Read the datasheet timing table at 3.3 V (the "VCC = 2 V / 4.5 V" columns: interpolate) and reason about it. If you have a logic analyzer, **capture** SER/SRCLK/RCLK and measure.
2. `TODO(2)`: Knight Rider. `TODO(3)`: pot → bar graph (lesson 03's bit tricks: what's the one-line expression for "n ones from the bottom"?).
3. `TODO(4)`, `TODO(5)`: the SPI version. Which SPI mode? Why must you wait for `spi_is_busy()` before pulsing RCLK?
4. Compare the printed times: bit-bang vs SPI. Explain the factor.
5. **Break it:** take out the 100 nF capacitor and turn all 8 LEDs on and off quickly. Anything weird? (Ground bounce. Maybe not visible, but know why it's there.)

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why does the 595 have *two* registers (shift + storage) instead of one?
2. ⭐ How many 595s could you chain and still update all LEDs at 1 kHz using SPI at 10 MHz?
3. What limits the SPI clock you can use with a 595 on a breadboard?
4. ⭐ Why must each LED have its own resistor rather than one shared resistor on the common GND?
5. The bit-banged driver works on any 3 pins; the SPI one only on SPI-capable pins. When is each the right choice?

## Stretch

- Chain a second 595 (if you have one). Your driver and its test already support `n_chips`.
- PWM brightness for 8 LEDs through the 595 ("binary code modulation"): refresh in a timer interrupt.
- Do it with DMA: SPI TX from a buffer with zero CPU involvement.
