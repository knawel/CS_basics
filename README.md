# CS Basics: From C to Bare Metal

A self-paced course that goes from "I can program" to "I know what every byte
on the microcontroller is doing". Each lesson is a small, self-contained folder
with a `README.md` (theory, tasks, questions) and starter code containing
`TODO`s for **you** to write.

> **Rule of the course:** prefer the datasheet over Stack Overflow, and your own
> code over a library. Libraries come *after* you know what they hide.

---

## Roadmap

```
 Phase 0  C basics (laptop)        types · printf · arrays · strings · pointers · .c/.h · tests
    │
 Phase 1  C on your laptop          memory · structs · bits · build pipeline · ring buffer
    │     (fast feedback, sanitizers, unit tests)
    │
 Phase 2  Bare metal: Pico 2        no SDK: own linker script, startup, vector table,
    │     (RP2350, Cortex-M33)      SWD debugging, Thumb-2 assembly, clocks, UART, IRQs
    │
 Phase 3  Drivers: Pico SDK         74HC595 · PIO assembly · I2C EEPROM · OLED
    │     (drivers tested on the host first, with fake hardware)
    │
 Phase 4  ESP32 + FreeRTOS          registers vs HAL · tasks/queues · portable drivers
    │
 Phase 5  Capstone                  data logger: Pico 2 + EEPROM + OLED + 595, ESP32 Wi-Fi bridge
```

Why this order:
- **Phases 0 and 1 run on the laptop.** You make memory bugs where AddressSanitizer catches them in a second, not on a board where they become a silent hang.
- **Phase 2 has no SDK.** You build the startup code, linker script and register access yourself, so nothing is hidden.
- **Phase 3 brings in the SDK,** now as a convenience rather than magic. Drivers are designed against interfaces and unit-tested on the host before touching hardware.
- **Phase 4 adds an RTOS.** You'll know what it gives you, because you did without it in Phase 2.

---

## Lessons

Legend: 🧑‍💻 = you write most of the code · 🧩 = fill in the gaps · 📖 = mostly reading/experimenting · ⚙️ = contains assembly

| # | Lesson | Board | Style | Key ideas |
|---|---|---|---|---|
| **Phase 0: C from scratch** |||||
| 00 | [C basics](lessons/00_c_basics/) | host | 🧩 🧑‍💻 | compiling, warnings, integer types, arrays, strings, pass-by-value, pointers, `.c`/`.h` |
| **Phase 1: C on the host** |||||
| 01 | [memory](lessons/01_memory/) | host | 🧩 | stack/heap/static, dangling pointers, ASan |
| 02 | [structs](lessons/02_structs/) | host | 🧩 | padding, `offsetof`, by-value vs pointer, function pointers, sorting |
| 03 | [bits](lessons/03_bits/) | host | 🧑‍💻 | masks, shifts, fields, endianness (test-driven) |
| 04 | [build pipeline](lessons/04_build_pipeline/) | host + ARM | 🧑‍💻 📖 ⚙️ | preprocess → compile → assemble → link, sections, `volatile`, your own Makefile |
| 05 | [ring buffer](lessons/05_ring_buffer/) | host | 🧑‍💻 | power-of-two indexing, SPSC, ISR safety (test-driven) |
| **Phase 2: bare metal (Pico 2, no SDK)** |||||
| 10 | [bare blink](lessons/10_bare_blink/) | Pico 2 | 🧩 ⚙️ | linker script, vector table, `.data`/`.bss` init, reset/pads/SIO |
| 11 | [SWD debugging](lessons/11_swd_debug/) | Pico 2 + Pico | 📖 🧩 ⚙️ | debugprobe, OpenOCD, GDB, HardFault analysis, SVD |
| 12 | [Thumb-2 assembly](lessons/12_thumb_asm/) | Pico 2 | 🧑‍💻 ⚙️ | AAPCS, writing `.S` files, calling C ↔ asm, DWT cycle counting |
| 13 | [clocks + UART](lessons/13_clocks_uart/) | Pico 2 | 🧑‍💻 | XOSC, clock tree, baud divisors, your own `printf` |
| 14 | [interrupts](lessons/14_interrupts/) | Pico 2 | 🧑‍💻 | SysTick, NVIC, UART RX IRQ + ring buffer, button debounce, races |
| 15 | [RISC-V (bonus)](lessons/15_riscv/) | Pico 2 | 🧑‍💻 ⚙️ | the same blink on the Hazard3 core; ARM vs RISC-V |
| **Phase 3: drivers (Pico SDK)** |||||
| 20 | [SDK tour](lessons/20_sdk_tour/) | Pico / Pico 2 | 📖 | what the SDK does for you, mapped to Phase 2 |
| 21 | [shift register](lessons/21_shift_register/) | Pico 2 | 🧑‍💻 | 74HC595 bit-bang → SPI, timing with a logic analyzer |
| 22 | [PIO](lessons/22_pio/) | Pico 2 | 🧑‍💻 ⚙️ | PIO assembly: 595 driver, frequency counter |
| 23 | [I2C EEPROM](lessons/23_i2c_eeprom/) | host → Pico 2 | 🧑‍💻 | `i2c_bus` interface, fake EEPROM tests, page writes, power-loss-safe log + CRC |
| 24 | [OLED](lessons/24_oled/) | host → Pico 2 | 🧑‍💻 | SSD1306, framebuffer, fonts, line drawing |
| **Phase 4: ESP32 + FreeRTOS** |||||
| 30 | [ESP32 registers](lessons/30_esp32_registers/) | ESP32 | 🧩 ⚙️ | W1TS/W1TC, Xtensa `CCOUNT`, HAL cost |
| 31 | [FreeRTOS](lessons/31_freertos/) | ESP32 | 🧑‍💻 | tasks, queues, mutexes, priorities, watchdog |
| 32 | [portable drivers](lessons/32_portable_drivers/) | ESP32 + Pico 2 | 🧑‍💻 | one driver, three platforms (host, Pico, ESP32) |
| **Phase 5** |||||
| 40 | [capstone](lessons/40_capstone/) | all | 🧑‍💻 | data logger + UART protocol + Wi-Fi bridge |

Shared code lives in:
- [`lessons/common/`](lessons/common/): a tiny unit-test header, plus **your** growing bare-metal mini-SDK for the RP2350 (filled in during Phase 2).
- [`lessons/drivers/`](lessons/drivers/): hardware-independent drivers (written in Phase 3, reused in Phases 4–5), each with a **fake chip** for host tests: `make -C lessons/drivers test`.
- [`lessons/common/pico_setup.cmake`](lessons/common/pico_setup.cmake): makes Phase 3 CMake projects find the tools in `~/.pico-sdk` offline.

---

## How to work through a lesson

1. Read the lesson `README.md`. Each one has **Goal → Background → Tasks → Questions → Stretch**.
2. Find the `TODO`s: `grep -rn TODO lessons/NN_*`.
3. Build or test with `make` (each lesson's README says which targets exist).
4. Fill in the lesson's `NOTES.md` template: predictions (before you run things) and short answers to the **Questions**. A line or two each is enough. ⭐ marks the core questions; the rest are optional. Writing a prediction down and then seeing it fail is where most of the learning happens.
5. Stuck? Open the `<details>` hints in the README one at a time, or ask the AI tutor (see [`AGENTS.md`](AGENTS.md)) for *a hint, not a solution*.
6. When you're done, ask the AI tutor to "review my NOTES for lesson NN": it checks your answers and points out what's wrong or vague.
7. Tick the lesson off below and commit.

## Progress

- [x] 00 C basics
- [ ] 01 memory
- [ ] 02 structs
- [ ] 03 bits
- [ ] 04 build pipeline
- [ ] 05 ring buffer
- [ ] 10 bare blink
- [ ] 11 SWD debugging
- [ ] 12 Thumb-2 assembly
- [ ] 13 clocks + UART
- [ ] 14 interrupts
- [ ] 15 RISC-V (bonus)
- [ ] 20 SDK tour
- [ ] 21 shift register
- [ ] 22 PIO
- [ ] 23 I2C EEPROM
- [ ] 24 OLED
- [ ] 30 ESP32 registers
- [ ] 31 FreeRTOS
- [ ] 32 portable drivers
- [ ] 40 capstone

---

## Docs

- [docs/setup.md](docs/setup.md): toolchain install for macOS and Linux, and VS Code setup
- [docs/hardware.md](docs/hardware.md): parts inventory, pinouts, gotchas
- [docs/datasheets.md](docs/datasheets.md): which document to open for what
- [docs/cheatsheets/](docs/cheatsheets/): GDB, Thumb-2 assembly, bit tricks
