# 11 notes: SWD debugging: see inside the running chip

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Task 4: crash investigation

| kind | CFSR (hex) | bit(s) set | your `reason` | faulting PC → line | why is it illegal? |
|---|---|---|---|---|---|
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |
| 4 | | | | | |
| 5 | | | | | |
| 6 | | | | | |

### Task 5: without `volatile` at `-O2`
- 

## Questions

1. ⭐ After `monitor reset halt`, which instruction is the PC at, and who put it there?
   - 

2. What's the difference between `step`/`next` and `stepi`/`nexti`?
   - 

3. Why can GDB write to the SIO registers while the CPU is halted? Who performs the write?
   - 

4. ⭐ Kind 6 might show `IMPRECISERR` instead of `PRECISERR`. What does "imprecise" mean, and why does it make debugging harder?
   - 

5. ⭐ For kind 2: why exactly is `0x10000100` an invalid target for a function pointer on Cortex-M?
   - 

6. `fault.S` chooses between MSP and PSP. When would the PSP be in use? (Preview: FreeRTOS in lesson 31.)
   - 

7. ⭐ Why do we route faults to a breakpoint plus a fast blink, instead of resetting the chip?
   -
