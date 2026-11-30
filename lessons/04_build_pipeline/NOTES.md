# 04 notes: The build pipeline: from `.c` to `.elf`

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Task: dependency tracking
Output of `touch src/mathx.h && make`:

```
```

## Questions

1. ⭐ After `-E`, where did `#include <stdio.h>` and `MATHX_VERSION` go?
   - 

2. In `mathx.o`, why is the call to `rotl` gone from `checksum` at `-O1`? Is `rotl` even in the symbol table?
   - 

3. ⭐ Fill in a table with columns *variable*, *section*, *in flash?*, *in RAM?* for every variable in `config.c` (including `device_name` **and** the string it points to).
   - 

4. `rx_buffer` is 4 KB. How much does it add to the `.elf`'s **flash** usage, and why?
   - 

5. Why does `square()` have to be `static inline` in a header? What breaks if you drop `static`?
   - 

6. ⭐ Why did `mismatch.c` link? What does the linker know about types?
   - 

6b. `make arm` prints warnings like "`_write` is not implemented and will always fail". What is `nosys.specs`, and who would normally provide `_write`?
   - 

7. ⭐ Explain the `wait_ready` assembly at `-O2`. Why is that a correct optimisation as far as C is concerned?
   - 

8. `volatile` is **not** enough to share a variable between an interrupt and the main loop in every case. Find a case where it isn't. (You'll meet this again in lesson 14.)
   -
