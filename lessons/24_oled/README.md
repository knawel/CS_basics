# 24: OLED display: pixels, fonts and frame rates 🧑‍💻

## Goal

Write an SSD1306 driver and a small graphics library (pixels, Bresenham lines,
rectangles, a font you design), test it on the host, then make it fast on the real display.

## Background

- The SSD1306 has its own 1 KB display RAM (GDDRAM), organised in **8 pages × 128 columns**,
  1 byte = 8 vertical pixels. You keep a copy in the MCU (the framebuffer), draw into it,
  and **flush** it all at once. That's "double buffering" in its simplest form.
- Every I2C transfer starts with a control byte: `0x00` means commands follow, `0x40` means data.
- At 400 kHz each byte costs ~22.5 µs, so a full frame (1024 bytes) takes about **23 ms**, which caps you at ~40 fps.

## Wiring

The same I2C bus as lesson 23 (GP4/GP5), OLED at `0x3C`. Both chips can stay connected.

## Tasks

1. **Host:** `cd ../drivers && make test` until `test_ssd1306` passes (init, pixels, clipping,
   lines in all directions, rectangles, glyphs, flush).
2. **Font:** design the remaining glyphs in `drivers/font5x7.h` (at least `0-9`, `A-Z`, `. : - %`).
   Graph paper first.
3. **On hardware:** `screen_hello()` should appear. Image upside down or mirrored? Fix it with the right commands (`0xA0/0xA1`, `0xC0/0xC8`). Garbage shifted 2 pixels sideways? It's an SH1106 (docs/hardware.md §2).
4. `TODO(1)`: scrolling graph. Note the fps and flush time it prints.
5. **Optimise:** only send the pages (8-row stripes) that changed since the last flush.
   Keep a `dirty` bitmask in `ssd1306_t`, set it in `gfx_pixel`, and use it in a new `ssd1306_flush_dirty()`. What fps do you get when only the text line changes?
6. Try I2C at 1 MHz. The SSD1306 is only specified for 400 kHz, so does it still work?

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why is the framebuffer layout "bit 0 = top pixel of the page", and how does that make `gfx_char` fast for page-aligned text?
2. Bresenham uses only integer additions. Why did that matter in 1962 and why does it still matter on an M0+?
3. ⭐ What's the theoretical maximum fps at 400 kHz for a full frame? For one dirty page?
4. Where else is "keep a shadow copy and send only the differences" used? (Hint: your web browser and React.)
5. ⭐ Why is `oled` a static global instead of a local in `main`? (Lesson 01 + stack size.)

## Stretch

- Generate the font table from a TTF with Python + Pillow.
- Use DMA to send the framebuffer so the CPU can draw the next frame meanwhile (the SDK's `hardware_dma` + I2C DREQ).
- A tiny UI: show the latest 4 EEPROM log entries from lesson 23 on screen, scroll with the button from lesson 14.
