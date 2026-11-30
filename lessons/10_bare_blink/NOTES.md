# 10 notes: Bare-metal blink: no SDK, nothing hidden

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. ⭐ Why is the first vector-table entry a stack address and not a function? Who reads it?
   - 

2. Why must `Reset_Handler`'s address in the table be odd?
   - 

3. ⭐ `.data` has two addresses (VMA and LMA). Explain both using the `make size` / `objdump -h` output.
   - 

4. ⭐ What would happen if `main()` used a global array before `Reset_Handler` zeroed `.bss`?
   - 

5. Decode `0x10210142` from `image_def.S` bit by bit, using the datasheet.
   - 

6. ⭐ Why use the atomic CLR alias for `RESETS_RESET` instead of `REG(x) &= ~bits`? Name a concrete scenario where read-modify-write goes wrong (hint: two cores, or an interrupt).
   - 

7. Why do you have to **wait** for `RESET_DONE`?
   - 

8. What does SIO stand for, and why doesn't it need atomic aliases?
   - 

9. Roughly how many CPU cycles does one iteration of `delay()` take? (Look at the disassembly. You'll *measure* it in lesson 12.)
   -
