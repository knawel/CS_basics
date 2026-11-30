# 01 notes: Memory: stack, heap, static, and how it goes wrong

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Task 1: where things live
- Bytes per call of `deeper()`:
- Which addresses change between runs (ASLR):

### Task 2: dangling pointers
- Predicted output (before running):
- Actual output:
- What `-O2` did:

### Task 4: bug zoo

| bug | plain run | ASan / UBSan says |
|---|---|---|
| 1 | | |
| 2 | | |
| 3 | | |
| 4 | | |
| 5 | | |

## Questions

1. ⭐ Why is `global_zero` in `.bss` and not `.data`? What would it cost in flash on a microcontroller if it were in `.data`?
   - 

2. ⭐ `literal` is a pointer to `"hello"`. Where does the pointer live, and where do the characters live? What happens if you do `((char *)literal)[0] = 'J'`?
   - 

3. Why does ISO C forbid converting a function pointer to `void *`? (Hint: think of chips with separate code and data address spaces, like AVR.)
   - 

4. Your stack frame for `deeper()` is larger than one `int`. What else is in it?
   - 

5. ⭐ In `dangling.c`, why did `innocent_bystander()` change the output?
   - 

6. In `test_static`, what does `a` point to after the second call? Name a real-world bug this pattern causes (hint: two tasks, or an interrupt).
   - 

7. ⭐ For each option A/B/C in `fixed.c`, give one situation where it's the right choice on a **microcontroller with 520 KB RAM and no OS**.
   - 

8. Bug 5 printed *something*. Why is "it printed a negative number" still a wrong mental model?
   -
