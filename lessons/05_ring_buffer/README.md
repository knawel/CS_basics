# 05: Ring buffer: the most useful data structure in firmware 🧑‍💻

## Goal

Build a lock-free single-producer/single-consumer (SPSC) byte FIFO. In lesson
14, a UART interrupt fills it and the main loop drains it. Along the way you
meet **power-of-two indexing**, **unsigned wrap-around**, and your first
real **concurrency** bug.

## Background

```
 storage (size 8, mask 7)      head = 13 → slot 13 & 7 = 5 (next write)
 ┌───┬───┬───┬───┬───┬───┬───┬───┐  tail = 10 → slot 10 & 7 = 2 (next read)
 │   │   │ X │ X │ X │   │   │   │  count = head - tail = 3
 └───┴───┴───┴───┴───┴───┴───┴───┘
```

- **Free-running indices:** head and tail only grow, and you mask them on each
  access. Unsigned subtraction is modulo 2³², so `head - tail` is right even
  after `head` wraps past `0xFFFFFFFF` (one test checks exactly this).
- **Why a power of two?** `i & mask` is one instruction. `i % size` on the
  Cortex-M0+ (no hardware divide) is a library call taking dozens of cycles,
  and that matters inside an interrupt handler.
- **SPSC without locks:** each index is written by only one side. The producer
  writes the data, then publishes it by bumping `head`. The consumer reads the
  data, then frees the slot by bumping `tail`.

## Tasks

1. **Implement `ringbuf.c`** (🧑‍💻, you write all of it) until `make test` passes.
2. `make asan && ./build/asan/test_ringbuf`: it must be clean.
3. **Stress test:** `make && ./build/stress`, several times. It probably passes.
4. **Is it correct?** `make tsan && ./build/tsan/stress`. Read the ThreadSanitizer
   report. Then fix it properly using C11 atomics:
   - `#include <stdatomic.h>` and make head and tail `_Atomic uint32_t`
   - the producer **publishes** with `atomic_store_explicit(&rb->head, h + 1, memory_order_release)`
   - the consumer **observes** with `atomic_load_explicit(&rb->head, memory_order_acquire)`
   - and the mirror image for `tail`
   
   Get TSan clean. Keep the old volatile version in git history so you can compare.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Prove (with a small numeric example) that `head - tail` is right when `head` has wrapped and `tail` hasn't.
2. What would break if the capacity were 2³² / 2 + 1, or not a power of two at all, while the counters are free-running?
3. ⭐ In `rb_put`, why must the byte be stored **before** `head` is incremented? Describe the exact failure if the order were swapped.
4. ⭐ The stress test passed with plain `volatile`, yet TSan reports a race. Who is right? What does `volatile` promise, and what doesn't it promise?
5. Your Mac is ARM (a weakly ordered memory model). A Linux x86 laptop is TSO. Why might the volatile version fail more often on one of them?
6. ⭐ On a **single-core** Cortex-M with an interrupt as the producer, is `volatile` enough? What about the **dual-core** RP2350 with one core producing and the other consuming? (Look up `DMB`.)
7. `rb_write` calls `rb_put` in a loop. What is wasteful about that, and how would you copy in at most two `memcpy` chunks?

## Stretch

- Make `rb_write`/`rb_read` use two `memcpy` chunks. Benchmark with `clock_gettime`.
- Compile `rb_put` for `-mcpu=cortex-m33 -O2 -S` with the volatile and the atomic version. Find the `dmb` instruction.
- Add a "high-water mark" (the largest count ever seen). It's what you'd use in lesson 14 to size the buffer for real.

<details><summary>Hint: rb_put</summary>

```c
if (rb_is_full(rb)) return false;
rb->buf[rb->head & rb->mask] = byte;
rb->head++;              /* publish */
return true;
```
</details>
