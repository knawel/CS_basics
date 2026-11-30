# 32: Portable drivers: one driver, three platforms 🧑‍💻

> Not build-verified (no ESP-IDF on the machine this was written on). Uses the
> ESP-IDF ≥ 5.2 I2C master driver (`driver/i2c_master.h`). Adapting to your exact IDF
> version is part of the exercise.

## Goal

Prove the design from Phase 3: `eeprom_24lc256.c`, `logstore.c` and `ssd1306.c` compile
**unchanged** for the host (with fakes), the Pico 2 (SDK), and the ESP32 (ESP-IDF). Only a
~100-line `i2c_bus_t` adapter is platform-specific. The best test: **the same EEPROM chip**
carries its log from the Pico to the ESP32 and back.

## Tasks

1. `TODO(1)`, `TODO(2)`: the ESP-IDF adapter. Read the design notes at the top of `i2c_bus_esp32.c`:
   the `nostop` write + read pair has to become a single `i2c_master_transmit_receive()`.
2. **Test the adapter's logic on the host first?** The pending-buffer logic is pure C. Pull it
   out into a function you can test with `test.h` against a fake "ESP API". (Optional, but it's the lesson-23 approach applied again.)
3. `TODO(3)`: move the EEPROM (holding the Pico's log) and the OLED to the ESP32. The log must open with the Pico's records.
4. Append records from the ESP32, move the chip back to the Pico (lesson 23 firmware), and check that it continues the sequence.
5. **Port the 595 too:** write a 10-line `set_pin` for ESP-IDF (`gpio_set_level`) and reuse `drivers/hc595.c`.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ What exactly in the record format (lesson 23 Q6) made step 3 work? What would have broken with `memcpy` of a struct compiled for the ESP32's Xtensa and the Pico's Cortex-M? (Hint: both are little-endian, so it's not endianness; check `sizeof` and padding with each compiler.)
2. The ESP-IDF API forced a buffering design. Where else do "impedance mismatches" between layers show up?
3. ⭐ List every place where the driver code depends on the platform. Is it truly zero?
4. ⭐ Where would you draw the line: when does an abstraction layer cost more than it saves? (Think about the HAL measurements in lesson 30.)

## Stretch

- Run the driver tests in CI: a GitHub Actions workflow that runs `make -C lessons/drivers test` on Linux and macOS.
- Add an `i2c_bus_t` implementation that **logs every transfer** and wraps another bus (a decorator). Use it to debug.
