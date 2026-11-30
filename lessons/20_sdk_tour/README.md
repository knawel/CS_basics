# 20: SDK tour: what the Pico SDK does for you 📖

## Goal

You built clocks, UART, printf and interrupts by hand in Phase 2. Now read the
**Pico SDK** and recognise your own code in it. After this lesson the SDK is no
longer magic, just a well-tested version of what you already know.

## Build

```sh
cmake -B build -G Ninja              # once; reads ../common/pico_setup.cmake
ninja -C build                       # → build/app.uf2, app.elf, app.dis, app.elf.map
picotool load -v -x build/app.uf2    # BOOTSEL mode
cmake -B build-rp2040 -G Ninja -DPICO_BOARD=pico && ninja -C build-rp2040   # same code for the RP2040 Pico
```
Output appears on the debug probe's serial port, as in lesson 13.

## Tasks (record your findings in NOTES.md)

1. **Startup:** open `$PICO_SDK_PATH/src/rp2_common/pico_crt0/crt0.S`. Find:
   the vector table, the `.data` copy, the `.bss` zeroing, and the IMAGE_DEF block
   (`embedded_start_block.inc.S`). Compare each with your `startup.c`/`image_def.S`.
2. **Before `main`:** which functions run before `main()`? (Hint: `runtime_init`, and
   `PICO_RUNTIME_INIT_FUNC`.) What does the SDK set `clk_sys` to? Compare with your 12 MHz.
3. **Clocks:** find where the SDK starts the XOSC and the PLL
   (`src/rp2_common/hardware_xosc/xosc.c`, `hardware_clocks/clocks.c`). Same registers as yours?
4. **GPIO:** read `gpio_init()` and `gpio_set_function()` in `hardware_gpio/gpio.c`. What does it do that your `gpio.c` doesn't?
5. **Your `rp2350.h` vs the SDK:** compare your addresses with `hardware/regs/*.h`
   and `hardware/structs/*.h`. The SDK uses **structs overlaid on registers**
   (`uart_hw->dr`). Why is that nicer than offsets? Is it any slower? (Check `app.dis`.)
6. **Size:** `arm-none-eabi-size build/app.elf` vs your lesson-14 `app.elf`. Use
   `build/app.elf.map` to find the 3 largest contributors. Is `printf` one of them?
7. **Two chips, one source:** build for `pico` (RP2040) and `pico2`. Diff the `.dis`
   of `gpio_xor_mask`. What changed: instruction set, SIO offsets?
8. `picotool info -a build/app.uf2`: what is "binary info", and where does it live in the ELF?

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Name three things the SDK does at startup that your Phase 2 code didn't do.
2. ⭐ When would you still *not* use the SDK? (Think: bootloader, size, certification, learning.)
3. The SDK's `printf` is not newlib's. Why did they write their own? (`pico_printf`)

## Stretch

- `pico_set_binary_type(app copy_to_ram)`: what changes in the map file and in crt0?
- Run a function on core 1 with `multicore_launch_core1()`, and look at how it's done (the SIO FIFO + boot ROM protocol).
