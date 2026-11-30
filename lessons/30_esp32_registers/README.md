# 30: ESP32 at register level 🧩 ⚙️

> Not build-verified (ESP-IDF wasn't installed when this lesson was written). If an
> API name has changed in your IDF version, fixing it is part of the exercise.

## Goal

Apply your Phase 2 skills to a completely different chip: an Xtensa LX6 dual-core with
a different memory map, a different bus and a "GPIO matrix". Measure the cost of the HAL.

## Background: ESP32 vs RP2350

| | RP2350 (Pico 2) | ESP32 |
|---|---|---|
| CPU | Cortex-M33 (ARMv8-M) | Xtensa LX6 (Cadence), 240 MHz |
| Code runs from | flash via XIP cache, or SRAM | flash via cache, or **IRAM** (`IRAM_ATTR`) |
| Memory | one flat SRAM | separate **IRAM** (instructions) and **DRAM** (data) regions |
| Set/clear pins | SIO `GPIO_OUT_SET/CLR` | `GPIO_OUT_W1TS/W1TC` ("write 1 to set/clear") |
| Pin muxing | FUNCSEL per pin | IO_MUX + a full crossbar "GPIO matrix" |
| Cycle counter | DWT `CYCCNT` | special register `CCOUNT` (`rsr`) |
| Boot | boot ROM → your image | ROM → 2nd-stage bootloader → partition table → app → FreeRTOS → `app_main` |

## Tasks

1. `idf.py set-target esp32 build` → it **fails** on the `_Static_assert`s. Find the addresses in the TRM (`TODO(1)`) until it builds.
2. `idf.py flash monitor`. Explain each printed address using the "System and Memory" chapter of the TRM (address map). Which ones are in IRAM, DRAM, or flash cache?
3. `TODO(2)`, `TODO(3)`: measure HAL vs register toggles. Read `gpio_set_level()` in the IDF source to explain the difference.
4. Look at the boot log (`idf.py monitor` right after reset) and identify: ROM bootloader, 2nd-stage bootloader, partition table, app start, `app_main`. Compare it with the Pico 2's boot (lesson 10).
5. `idf.py size-components`: how big is the "empty" FreeRTOS + IDF system compared with your bare-metal Pico image?

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. Why does the ESP32 need `IRAM_ATTR` for interrupt handlers that must run while flash is being written?
2. ⭐ W1TS/W1TC vs read-modify-write: same reasoning as the RP2350's atomic aliases (lesson 10 Q6)?
3. ⭐ Where is `app_main` called from? What task is it running in, with how much stack?
4. Why might the first measurement be slower than later ones? (Cache, again.)

## Stretch

- Configure the pin without `gpio_set_direction`: IO_MUX `MCU_SEL` = GPIO function, and the GPIO matrix `FUNCn_OUT_SEL_CFG` = 256 (simple GPIO). TRM: "IO_MUX and GPIO Matrix".
- Write a tiny Xtensa assembly function (`.S` in the component) and call it from C: compare the calling convention (windowed registers!) with Thumb-2.
