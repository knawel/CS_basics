# 22: PIO: tiny programmable I/O processors ⚙️ 🧑‍💻

## Goal

The RP2350 has **3 PIO blocks × 4 state machines**. Each one runs a tiny
assembly program (only 9 instructions, 32 instruction slots per block) with
**cycle-exact timing**, independently of the CPU. You'll write a
74HC595 driver in PIO assembly, then build a frequency counter.

## Background

- A **state machine** has two 32-bit shift registers (OSR = out, ISR = in), two scratch
  registers (X, Y), FIFOs to and from the CPU, and a program counter. Every instruction takes **1 cycle**
  (plus optional delay cycles `[n]`).
- **Side-set:** every instruction can *also* drive some pins at the same time. Perfect for clocks.
- **pioasm** turns `.pio` into a C header (`build/hc595.pio.h`). Open it: your program is an array of 16-bit words.
- Read: RP2350 datasheet, "PIO" chapter (it's one of the best-written chapters). The SDK
  examples in `$PICO_SDK_PATH/../examples` if you have them, or on GitHub (`pico-examples/pio`).

## Wiring

Lesson 21's 595 + LEDs, unchanged. Plus **a jumper from GP15 (PWM out) to GP14 (counter in)**.

## Tasks

1. **Part A:** complete `hc595.pio` (3–4 instructions). Build, flash, and the LED should run
   QA→QH twice. Compare it with the bit-bang version from lesson 21: who's using the CPU now?
2. Change the clock to 10 MHz (`hc595_program_init(..., 10e6f)`). Still OK? 25 MHz?
3. **Part B:** run the frequency counter. Try PWM frequencies 1 kHz, 100 kHz, 1 MHz, 10 MHz, 30 MHz.
   Where does it break down, and why exactly there? (Count the cycles per edge in the program.)
4. **Read the generated code:** decode one instruction word from `build/hc595.pio.h` by hand
   using the datasheet's instruction encoding table.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why does `edge_counter` count *down*? What's the trick with `~x`? And why does `jmp x-- top` work whether or not the jump is taken?
2. Why is `pio_sm_exec` ("force an instruction") safe to use while the program is running? What could go wrong?
3. ⭐ What's the maximum frequency the counter can measure at 150 MHz, in theory?
4. ⭐ PIO vs SPI vs bit-bang for the 595: one advantage of each.
5. What other protocols could you implement in PIO that the chip has no hardware for? (Name three.)

## Stretch

- **Resonator:** build a Pierce oscillator around the 3.579545 MHz resonator (needs a 74HCU04 inverter: see docs/hardware.md §6), feed it to GP14, and measure its real frequency and drift with your counter. Compare against the 12 MHz crystal.
- Make the counter **gate itself** precisely: use a second state machine (or the PIO IRQ flags) to measure over exactly N cycles.
- Use DMA to feed the 595 state machine from a buffer: an LED animation with 0 % CPU.
- Write a PIO UART TX (`pico-examples/pio/uart_tx` shows how in ~6 instructions) and compare with your PL011 driver.

<details><summary>Hint: Part A bit loop</summary>

```
bitloop:
    out pins, 1         side 0
    jmp x-- bitloop     side 1
    set pins, 1         side 0
    set pins, 0         side 0
```
Why does SER change on the instruction where SRCLK is *low*?
</details>
