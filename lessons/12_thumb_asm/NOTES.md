# 12 notes: Thumb-2 assembly: talk to the CPU directly

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. For `asm_delay_cycles`, what did the DWT measure for one loop iteration, and why isn't it 1 cycle? (Look up the Cortex-M33 branch timing.)
   - 

2. ⭐ Where did the assembler put the constant `0xd0000028` for `ldr r0, =...`? Show the disassembly. Why can't a single Thumb instruction hold an arbitrary 32-bit constant?
   - 

3. ⭐ In `asm_call_twice`, which register did you keep `fn` in, and why that one? What would break if you used `r1`?
   - 

4. ⭐ Why must the stack stay 8-byte aligned at a call? (Hint: `ldrd`, `double`, and lesson 11's kind 4.)
   - 

5. Cycles per word: your simple copy, your `ldm`/`stm` copy, and GCC's at `-Og` and `-O2`. Explain the ranking.
   - 

6. In the pass case, the harness blinks with *your* `asm_led_toggle` and `asm_delay_cycles` only. How fast is the system clock right now? (Count the blinks and use your cycle measurement. You'll set it explicitly in lesson 13.)
   - 

7. ⭐ When is writing assembly by hand actually justified in modern firmware? Give 3 cases (hint: you've already written two of them).
   -
