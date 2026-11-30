# 24 notes: OLED display: pixels, fonts and frame rates

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. ⭐ Why is the framebuffer layout "bit 0 = top pixel of the page", and how does that make `gfx_char` fast for page-aligned text?
   - 

2. Bresenham uses only integer additions. Why did that matter in 1962 and why does it still matter on an M0+?
   - 

3. ⭐ What's the theoretical maximum fps at 400 kHz for a full frame? For one dirty page?
   - 

4. Where else is "keep a shadow copy and send only the differences" used? (Hint: your web browser and React.)
   - 

5. ⭐ Why is `oled` a static global instead of a local in `main`? (Lesson 01 + stack size.)
   -
