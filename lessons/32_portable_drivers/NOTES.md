# 32 notes: Portable drivers: one driver, three platforms

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. ⭐ What exactly in the record format (lesson 23 Q6) made step 3 work? What would have broken with `memcpy` of a struct compiled for the ESP32's Xtensa and the Pico's Cortex-M? (Hint: both are little-endian, so it's not endianness; check `sizeof` and padding with each compiler.)
   - 

2. The ESP-IDF API forced a buffering design. Where else do "impedance mismatches" between layers show up?
   - 

3. ⭐ List every place where the driver code depends on the platform. Is it truly zero?
   - 

4. ⭐ Where would you draw the line: when does an abstraction layer cost more than it saves? (Think about the HAL measurements in lesson 30.)
   -
