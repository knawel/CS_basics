# 01: Memory: stack, heap, static, and how it goes wrong

## Goal

Be able to look at any variable and say **where it lives, how long it lives,
and who frees it**. Learn to make the tools find memory bugs for you.

## Background

A running C program's memory (simplified, on your laptop):

```
high addresses   ┌──────────────┐
                 │    stack     │  locals, return addresses. Grows DOWN. Freed automatically on return.
                 │      ↓       │
                 │      ↑       │
                 │    heap      │  malloc/free. You manage it.
                 ├──────────────┤
                 │    .bss      │  globals/statics initialised to 0 (not stored in the file!)
                 │    .data     │  globals/statics with an initial value
                 │   .rodata    │  const data, string literals
                 │    .text     │  machine code
low addresses    └──────────────┘
```

On the Pico 2 (Phase 2) you'll lay this map out **yourself** in a linker
script: `.text` and `.rodata` in flash at `0x10000000`, `.data`/`.bss`/heap/stack
in SRAM at `0x20000000`. Today you see it from the outside.

The key idea: **a pointer is just a number**. Nothing stops you
from keeping it after the memory it points to is gone. There's no garbage
collector and no bounds checking, so a bug doesn't crash right away.
It shows up later, somewhere else.

Read: *K&R* ch. 5, or *Modern C* (Gustedt, free PDF) ch. 6, 12, 13.

## Tasks

### 1. Where things live (`where.c`) 🧩
1. Finish `TODO(1)`, then run `make run P=where | sort -k2`.
2. Label every line with its region (text / rodata / data / bss / heap / stack).
3. From the `stack-frame` lines, work out how many bytes one call of `deeper()` uses.
4. Run it twice. Which addresses change? Look up **ASLR**.

### 2. Dangling pointers (`dangling.c`) 📖
1. Predict the output and write the prediction down **before** running it.
2. `make run P=dangling`, then `make asan P=dangling`.
3. Build it optimised and compare: `make clean && make CFLAGS="-std=c11 -O2" && ./build/dangling`.
   Try both `gcc` and `clang` if you have both (`make CC=gcc ...`). On Linux, GCC at `-O2`
   often makes the function return **NULL**. Find out why.

### 3. Fix it properly (`fixed.c`) 🧩
Implement `TODO(3a)`, `TODO(3b)` and `TODO(3c)` until `make test` passes. Then
`make asan && ./build/asan/fixed`: no reports allowed.

### 4. Bug zoo (`bugs.c`) 📖
For each bug 1–5, run it plain and under `make asan P=bugs ARGS=n`. Record the results.
On macOS, LeakSanitizer isn't supported by Apple clang. Use
`leaks --atExit -- ./build/bugs 3`.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why is `global_zero` in `.bss` and not `.data`? What would it cost in flash on a microcontroller if it were in `.data`?
2. ⭐ `literal` is a pointer to `"hello"`. Where does the pointer live, and where do the characters live? What happens if you do `((char *)literal)[0] = 'J'`?
3. Why does ISO C forbid converting a function pointer to `void *`? (Hint: think of chips with separate code and data address spaces, like AVR.)
4. Your stack frame for `deeper()` is larger than one `int`. What else is in it?
5. ⭐ In `dangling.c`, why did `innocent_bystander()` change the output?
6. In `test_static`, what does `a` point to after the second call? Name a real-world bug this pattern causes (hint: two tasks, or an interrupt).
7. ⭐ For each option A/B/C in `fixed.c`, give one situation where it's the right choice on a **microcontroller with 520 KB RAM and no OS**.
8. Bug 5 printed *something*. Why is "it printed a negative number" still a wrong mental model?

## Stretch

- Make `deeper()` recurse forever. What happens on your laptop? (`ulimit -s` shows the stack limit.) On a microcontroller without an MMU, what would happen instead?
- Add a `static` local counter to `deeper()` that counts the total number of calls. Where is it stored?

<details><summary>Hint: Task 2.3, the NULL</summary>

Returning the address of a local is undefined behaviour, so the compiler is
allowed to return anything. GCC deliberately returns `NULL` so the bug crashes
early instead of corrupting memory quietly.
</details>

<details><summary>Hint: TODO(3c)</summary>

`snprintf(NULL, 0, ...)` returns the length it *would* need. Add 1 for the `'\0'`.
</details>
