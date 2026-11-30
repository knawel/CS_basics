# 14: Interrupts: doing several things "at once" 🧑‍💻

## Goal

Let the hardware call **your** functions: a periodic timer, incoming UART
bytes, a button press. Connect it to the ring buffer you built in lesson 05.
Then produce a real **race condition**, measure it, and fix it.

## Background

- **Exceptions vs interrupts:** on Cortex-M everything is an "exception" with a
  number. 1–15 are the core's own (Reset, HardFault, SysTick, ...); 16 and up are
  the chip's peripherals: **vector-table entry 16 + n** is RP2350 IRQ *n*.
- **On entry** the hardware pushes r0–r3, r12, lr, pc and xPSR (you decoded that
  frame in lesson 11), and calls your handler **like a normal C function**. That's why
  Cortex-M handlers need no special `__attribute__((interrupt))`.
- **NVIC:** enables, prioritises and tracks pending state for the IRQs.
- **The peripheral and the NVIC are two separate switches.** The UART must be told
  *which* events raise its IRQ line (`UARTIMSC`), and the NVIC must let that line through (`ISER`).
- **The golden rules for ISRs:** keep them short, never block, share data only through
  structures designed for it (the ring buffer!), and make shared variables `volatile`.

### Wiring

A push button between **GPIO 15** and **GND** (the internal pull-up keeps it high).
The UART comes over the debug probe as before.

## Tasks

1. **`irq.c`** `TODO(1)`–`TODO(3)`: the NVIC helpers and critical sections (inline asm, as in lesson 12).
2. **Vector table** (in `../common/rp2350/startup.c`): extend it to 16 + 52 entries.
   Use C designated initialisers: `[16 + 33] = UART0_IRQHandler`. Add weak aliases for the new handlers.
   **Also set `VTOR`** (`0xE000ED08`) to `vector_table` in `Reset_Handler`: don't rely on the boot ROM.
3. **SysTick** `TODO(4)`: 1 ms tick. Check: `u` in the shell shows uptime increasing at real-time speed.
4. **UART RX** `TODO(5)`–`TODO(7)`: the ISR fills the ring buffer, and main drains it into a
   line-based shell. Paste a long text into `tio` quickly. Does `rx_dropped` grow? Why, and how would you fix it?
5. **Button** `TODO(8)`–`TODO(10)`: count presses with debouncing. Try it without the
   30 ms filter first and see how many "presses" one press makes.
6. **The race** `TODO(11)`: run it, type `s` a few times, and watch `torn` grow.
   Explain it in NOTES.md (draw the timeline), then fix it with a critical section. `torn` must stay 0.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why does every handler need to be **in the vector table** *and* enabled in the NVIC *and* enabled in the peripheral? What happens if you forget each one?
2. Unused vector entries are 0 in a designated-initialiser table. What happens if such an IRQ fires? What's a better default?
3. ⭐ Why must `UART0_IRQHandler` drain the FIFO **in a loop**? Why do you also need the *receive timeout* interrupt (RTIM)?
4. Why does the IO_BANK0 interrupt need an explicit acknowledge (write-1-to-clear), but the UART's doesn't?
5. ⭐ In `race_check`, which interleaving makes `a != b`? Would making `pair_a`/`pair_b` "more volatile" help? Why does `irq_save`/`irq_restore` fix it?
6. Why does `irq_restore` write back the old PRIMASK instead of simply executing `cpsie i`?
7. `millis() - next_blink` is cast to `int32_t`. What bug does the cast prevent, and after how many days would it show up?
8. ⭐ Your ring buffer from lesson 05 has one producer (ISR) and one consumer (main). Why is it safe **without** a critical section, when `pair_a/pair_b` isn't?
9. What happens to the system if `UART0_IRQHandler` calls `uprintf` with a long message at 115200 baud? (Lesson 13 Q8.)

## Stretch

- `wfi` (wait for interrupt) in the main loop: measure how often the loop runs now. Why does part D almost never tear then?
- Priorities: make SysTick lower priority than the UART and prove (with a GPIO toggle in each handler and a logic analyzer) that the UART handler can **pre-empt** SysTick.
- TX by interrupt too: a second ring buffer for outgoing bytes, so `uprintf` never blocks.
- Replace the button's busy debounce with a proper state machine driven by SysTick.

<details><summary>Hint: NVIC register for IRQ n</summary>

`ISER[n / 32]`, bit `n % 32`. The registers are 4 bytes apart: `NVIC_ISER0 + 4 * (n / 32)`. ISER0 is at `0xE000E100`, ICER0 at `0xE000E180`, ICPR0 at `0xE000E280`, IPR0 at `0xE000E400`.
</details>

<details><summary>Hint: GPIO 15 interrupt bits</summary>

Each INTR/INTE register covers 8 GPIOs with 4 bits each (LEVEL_LOW, LEVEL_HIGH, EDGE_LOW, EDGE_HIGH).
GPIO 15 → register 1 (`INTR1` / `PROC0_INTE1`), bit (15 % 8) × 4 + 2 = **30** for EDGE_LOW.
</details>
