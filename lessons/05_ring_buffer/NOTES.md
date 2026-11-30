# 05 notes: Ring buffer: the most useful data structure in firmware

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. ⭐ Prove (with a small numeric example) that `head - tail` is right when `head` has wrapped and `tail` hasn't.
   - 

2. What would break if the capacity were 2³² / 2 + 1, or not a power of two at all, while the counters are free-running?
   - 

3. ⭐ In `rb_put`, why must the byte be stored **before** `head` is incremented? Describe the exact failure if the order were swapped.
   - 

4. ⭐ The stress test passed with plain `volatile`, yet TSan reports a race. Who is right? What does `volatile` promise, and what doesn't it promise?
   - 

5. Your Mac is ARM (a weakly ordered memory model). A Linux x86 laptop is TSO. Why might the volatile version fail more often on one of them?
   - 

6. ⭐ On a **single-core** Cortex-M with an interrupt as the producer, is `volatile` enough? What about the **dual-core** RP2350 with one core producing and the other consuming? (Look up `DMB`.)
   - 

7. `rb_write` calls `rb_put` in a loop. What is wasteful about that, and how would you copy in at most two `memcpy` chunks?
   -
