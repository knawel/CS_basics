# 30 notes: ESP32 at register level

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. Why does the ESP32 need `IRAM_ATTR` for interrupt handlers that must run while flash is being written?
   - 

2. ⭐ W1TS/W1TC vs read-modify-write: same reasoning as the RP2350's atomic aliases (lesson 10 Q6)?
   - 

3. ⭐ Where is `app_main` called from? What task is it running in, with how much stack?
   - 

4. Why might the first measurement be slower than later ones? (Cache, again.)
   -
