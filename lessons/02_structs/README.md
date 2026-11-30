# 02: Structs: layout, padding, passing, function pointers

## Goal

Know exactly how many bytes a struct takes and why. Know what physically
happens when you pass, copy or swap one. Learn **function pointers**: they're
how C does "interfaces", and Phase 3 drivers are built on them.

## Background

- **Alignment:** a 4-byte `int` wants an address divisible by 4. The compiler
  inserts **padding** bytes to make that happen, both between members and at the
  end (so arrays of the struct stay aligned).
- `offsetof(T, m)` gives the byte offset of member `m`. `_Alignof(T)` gives the
  alignment of the type.
- **Passing by value copies the whole struct.** A 124-byte struct passed by value
  means 124 bytes copied onto the stack on every call.
- `__attribute__((packed))` removes padding. That's great for matching a wire
  format, but on some CPUs reading a misaligned field costs several instructions
  (you'll see this in the assembly).
- **Function pointers:** `int (*f)(void)` is a variable holding the address of a
  function. Python passes functions around without thinking about it. C can do
  the same, it just writes the type out.

## Tasks

### 1. Predict the layout (`layout.c`) 🧩
1. Fill in every `??` in the comments **with your prediction**. Draw the bytes on paper.
2. `TODO(1)`: write the `SHOW` macro. `TODO(2)`: show all the structs.
3. `make run P=layout` and compare with your predictions. Explain every mismatch.
4. Reorder `Packet`'s members by hand so it has no padding. What is the rule?

### 2. Sensor bank (`sensor.c`) 🧩
Implement `TODO(3)` until these pass in `make test`: fill, calibrate, swap, bubble sort.
Rules: no `malloc`, always pass `SensorBank *`, never copy the bank itself.
Then `make run P=demo`.

### 3. Function pointers 🧩
Implement `TODO(4)`: the comparators and `bank_sort_by`. The last test uses the
C library's `qsort` **with your own comparator**. Read how the adapter works.

### 4. What does passing cost? 📖 ⚙️
`make asm` compiles `passing.c` for the Cortex-M33 (Pico 2) and the
Cortex-M0+ (Pico/RP2040). Open `build/passing_m33.s`:
- In `call_by_value`, find the copy of the struct. Is it a loop, `memcpy`, or a run of `ldm`/`stm`?
- Compare `read_packed` with `read_normal` in **both** files. Count the instructions.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ `sizeof(SensorReading)`, and how many of those bytes are padding?
2. During `reading_swap`, how many bytes are copied in total?
3. ⭐ After sorting, did the **addresses** printed by `bank_print` change, or only the contents? Does `name` move?
4. ⭐ Why does `return a->calibrated - b->calibrated;` make a broken comparator? (Two separate reasons.)
5. Why is bubble sort **stable**, and why did the test check it?
6. Why does the M0+ need many instructions for `read_packed` while the M33 needs one? Which RP2040 limitation causes this?
7. ⭐ When should firmware use `packed`, and when should it avoid it?
8. Where in Phase 2/3 would you pass a function pointer instead of calling a function directly? (Think of `next_raw`.)

## Stretch

- Make `bank_sort_by` generic like `qsort`: `void *base, size_t n, size_t size, int (*cmp)(const void*, const void*)`. Swap bytes with a small loop, not `memcpy` of an unknown size.
- Count the swaps and comparisons. Bubble vs selection sort: which one does fewer **swaps**, and why might that matter when the "array" is in EEPROM (lesson 23)?

<details><summary>Hint: SHOW macro</summary>

```c
printf("%-30s offset %2zu  size %2zu\n", #type "." #member, offsetof(type, member), sizeof(((type *)0)->member))
```
`sizeof` doesn't evaluate its operand, so `((type *)0)->member` is safe there.
</details>

<details><summary>Hint: comparator</summary>

`(a > b) - (a < b)` gives -1, 0 or 1 without subtracting.
</details>
