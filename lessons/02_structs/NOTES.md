# 02 notes: Structs: layout, padding, passing, function pointers

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Task 1: layout
Predictions go in the `??` comments in `layout.c`. Mismatches and why:
- 

## Questions

1. ⭐ `sizeof(SensorReading)`, and how many of those bytes are padding?
   - 

2. During `reading_swap`, how many bytes are copied in total?
   - 

3. ⭐ After sorting, did the **addresses** printed by `bank_print` change, or only the contents? Does `name` move?
   - 

4. ⭐ Why does `return a->calibrated - b->calibrated;` make a broken comparator? (Two separate reasons.)
   - 

5. Why is bubble sort **stable**, and why did the test check it?
   - 

6. Why does the M0+ need many instructions for `read_packed` while the M33 needs one? Which RP2040 limitation causes this?
   - 

7. ⭐ When should firmware use `packed`, and when should it avoid it?
   - 

8. Where in Phase 2/3 would you pass a function pointer instead of calling a function directly? (Think of `next_raw`.)
   -
