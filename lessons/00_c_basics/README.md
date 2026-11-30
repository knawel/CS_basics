# 00: C basics

## Goal

Write, compile and test small C programs on your laptop without looking things
up every few lines. Know the handful of places where C **silently does
something you might not expect**: integer types, division, signedness,
arrays, strings, and passing arguments. Lesson 01 assumes all of this.

No board today. A microcontroller adds a flashing step and takes away your
error messages. You want your first C mistakes to happen where the compiler and
the sanitizers can explain them.

## Background

### Where C surprises you

| You might expect | C actually does | Why it matters on a microcontroller |
|---|---|---|
| You run the source file | `cc file.c -o prog` makes a native binary, then `./prog` runs it | The chip only runs machine code. No interpreter fits in 520 KB. |
| Values carry their type at run time | Types belong to **variables** and are fixed at compile time | The compiler knows the size of every value and lays out the memory for you. |
| Integers grow as needed | `int` is a fixed number of bits (usually 32) | Overflow wraps or is **undefined**. Registers are 32 bits. |
| `-7 / 2` rounds down to `-4` | `-7 / 2 == -3` (truncates towards 0) | Off-by-one in every negative calculation. |
| A list knows its length | An array doesn't. You pass `n` next to it. | There's no object header, just bytes. |
| `xs[10]` out of range is an error | `xs[10]` reads whatever is there | No exception. A bug here corrupts memory somewhere else. |
| Strings know their length | A string is a `char` array ending in `'\0'` | `strlen` walks the bytes until it finds the 0. |
| `a = b` gives two names for one object | `a = b` copies the bytes | Each variable is its own box at its own address. |
| `f(x)` can change the object `x` refers to | `f(x)` gets a **copy** | To let `f` change your variable, pass its address: `f(&x)`. |
| Return several values | Return one value. Others go out through pointers. | `void divmod(int a, int b, int *q, int *r)` |
| Errors are exceptions | Return an error code or `bool` | No exceptions in embedded C. |
| `import` loads a module | `#include "foo.h"` **pastes text**. The linker joins `.c` files. | Lesson 04 takes this apart step by step. |
| Format strings check their arguments | `printf("%d\n", x)`: you must match the format to the type | A wrong `%` is undefined behaviour. `-Wall` catches it. |

### Format specifiers you'll use all the time

| Type | `printf` | Notes |
|---|---|---|
| `int` | `%d` | |
| `unsigned int` | `%u`, `%x` (hex) | |
| `size_t` | `%zu` | the type of `sizeof` and `strlen` |
| `char` | `%c` (as a character), `%d` (as a number) | |
| `double` / `float` | `%f`, `%.3f` | a `float` is promoted to `double` when you pass it to `printf` |
| string (`char *`) | `%s` | must end in `'\0'` |
| pointer | `%p` | cast the pointer to `(void *)` |
| `uint32_t` | `%" PRIu32 "` from `<inttypes.h>`, or cast to `unsigned` | you'll see this in Phase 2 |

### Warnings are your type checker

In C, compiler warnings are your type checker and linter. **Always** build with
`-Wall -Wextra`. The Makefile does this for you. A program that "works" but
prints warnings is a bug that hasn't happened yet.

Read: *Modern C* (Jens Gustedt, free PDF) ch. 1–6, or *K&R* ch. 1–2. Skim
them, don't study them. The tasks are the study.

## Tasks

`make` builds everything into `build/`. `make run P=<name>` builds and runs one
program. `make test` runs the tests. `make asan P=<name>` builds with
AddressSanitizer + UndefinedBehaviorSanitizer and runs the program.

### 1. Compile by hand, then listen (`hello.c`) 🧩
1. Build it with **no** warning flags and run it:
   `cc hello.c -o hello && ./hello`.
   One line of the output is wrong. Which one?
2. Build it again with `cc -Wall -Wextra hello.c -o hello`. Read each warning
   out loud: file, line, column, what it says.
3. Fix both bugs. Result: **zero warnings** with `-Wall -Wextra`, and the
   output is correct. (Question 2 asks you to explain the comparison bug.)
4. Run `./hello; echo $?`. Where does that number come from? Change it and run again.
5. Delete the `hello` binary (`rm hello`). From now on use `make`.

### 2. Numbers are bits (`types.c`) 📖🧩
1. Before you run anything, fill in the **predict** column of this table in
   `NOTES.md`. Then run `make run P=types` and fill in what actually printed.
   A wrong prediction is the useful part: write one line on why for each miss.

   | Expression | You predict | C prints |
   |---|---|---|
   | `7 / 2` | | |
   | `-7 / 2` | | |
   | `-7 % 2` | | |
   | `uint8_t 250 + 10` | | |
   | `0u - 1` | | |
   | `INT_MAX + 1` | | |
   | `'A' + 1` | | |
   | `-1 < 1u` | | |
   | `(int)-3.99` | | |

2. `TODO(2)`: add the missing `SHOW_SIZE` lines. Predict every size first.
3. `make asan P=types`. One line produces a `runtime error`. Which one, and
   why didn't the plain build complain?

### 3. Values and addresses (`pointers.c`) 🧩
1. Predict what `broken_swap` prints and what `a`/`b` are after it. Then run
   `make run P=pointers`. Compare the address of `a` inside `broken_swap` with
   the one in `main`. What does that tell you about how arguments are passed?
2. `TODO(3)`: implement `swap`. The `after swap:` line must show `a=2 b=1`.
3. Look at the addresses of `xs[0]`…`xs[3]`. How far apart are they? Why
   exactly that far?
4. The compiler printed a warning for `how_big`. Read it. It answers Question 5.

### 4. A tiny library (`minilib.c`) 🧑‍💻
The interface is in `minilib.h` and the tests in `test_minilib.c`. **Read both
first.** Implement `TODO(4a)`–`TODO(4g)` in `minilib.c` one at a time.
Result: `make test` passes, then `make asan && ./build/asan/test_minilib`
reports nothing.

Suggested order: `mini_sum` → `mini_len` → `mini_count` → `mini_argmax` →
`mini_reverse` → `mini_divmod` → `mini_parse_uint`.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. `cc hello.c -o hello` produced a new file. What is in it, and why can the
   chip run that file but not `hello.c` itself?
2. ⭐ In `hello.c`, why was `-5 < 10` false? What rule did C apply, and how
   would you write the comparison so it's correct?
3. ⭐ Which sizes from `TODO(2)` are guaranteed by the C standard, and which
   depend on the machine? Why do embedded programmers use `uint32_t` instead of `int`?
4. ⭐ Unsigned wrap-around is *defined* behaviour. Signed overflow is
   *undefined*. What is the compiler allowed to do with undefined behaviour?
   (Lesson 01 shows you an example.)
5. ⭐ `sizeof xs` in `main` and in `how_big` printed different numbers. Why?
   What does this mean for every C function that takes an array?
6. What would go wrong if `minilib.h` had no include guard and some file
   included it twice? (Try it: add a second `#include "minilib.h"` to
   `test_minilib.c`, remove the guard, run `make`, then put both back.)
7. `mini_parse_uint` returns a `bool` and writes the number through a pointer.
   Compare that with a function that throws an exception on bad input. Which
   one forces the caller to think about the error?

## Stretch

- Uncomment the last check in `test_parse_uint` and make it pass: detect
  overflow *before* it happens, without using a wider type.
- Write `mini_max` for `double` arrays. Does the code change? (C has no
  generics. Lesson 02 shows how `qsort` gets around this with `void *`.)
- Compile `types.c` with `make clean && make CFLAGS="-std=c11 -O2"` and
  compare the `INT_MAX + 1` line. Did anything change? Try `CC=gcc` on Linux.
- Write `mini_find(const char *s, char c)` that returns the index or `-1`.
  Which return type do you choose, and why is that awkward? (Compare with
  `size_t` and the `-1 < 1u` result.)

<details><summary>Hint: Task 1, the warnings</summary>

`strlen` returns `size_t`, not `int`. Look at the format table above. The
compiler suggests `%lu`, which happens to work on your Mac, but `%zu` is the
portable answer.

For the comparison: when an `int` and an `unsigned int` meet, the `int` is
converted to `unsigned`. What is `-5` as an unsigned 32-bit number?
</details>

<details><summary>Hint: TODO(4c), reverse with size_t</summary>

`size_t` can't be negative, so `n - 1` with `n == 0` is a huge number, and a
loop condition like `j >= 0` is always true. Either return early for small `n`,
or loop `i` from `0` to `n / 2` and compute the other index as `n - 1 - i`.
</details>

<details><summary>Hint: TODO(4f), divmod</summary>

C's `/` truncates towards zero; floor division rounds down (towards minus
infinity). They agree whenever the remainder is 0 or has the same sign as
`b`. When the remainder is non-zero and its sign differs from `b`'s, the floor
quotient is one smaller and its remainder is `r + b`.
</details>

<details><summary>Hint: TODO(4g), parse</summary>

Loop over the characters until `'\0'`. Each step: check that the character is
between `'0'` and `'9'`, then `value = value * 10 + (c - '0')`. An empty
string is an error. Decide that before the loop.
</details>
