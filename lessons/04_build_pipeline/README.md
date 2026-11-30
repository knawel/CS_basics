# 04: The build pipeline: from `.c` to `.elf` 🧑‍💻 📖 ⚙️

## Goal

Understand what `make`, `idf.py` and the Pico SDK hide: **preprocess →
compile → assemble → link**. Read object files with `nm`, `objdump` and
`size`. Understand `volatile`. Then write your **own Makefile from scratch**
(there is none in this folder).

## Background

```
main.c ──cpp──► main.i ──cc1──► main.s ──as──► main.o ─┐
mathx.c ─────────────────────────────────────► mathx.o ├──ld──► app.elf ──objcopy──► app.bin / .uf2
config.c ────────────────────────────────────► config.o┘   ▲
                                               linker script (where each section goes)
```

- **`.o` (object file):** machine code plus a **symbol table** plus *relocations*
  ("fill in the address of `clamp` here later").
- **Linker:** joins the `.o` files, resolves symbols, and places sections at
  addresses. On the Pico that's *your* linker script (lesson 10).
- **Sections:** `.text` (code), `.rodata` (const), `.data` (initialised RW: stored in flash, copied to RAM at boot), `.bss` (zeroed RW: takes no space in flash).
- **Linkage:** `static` at file scope means "private to this `.o`". In `nm` output it shows as a lowercase letter.

Your laptop produces Mach-O (macOS) or ELF (Linux) files, so the tools differ.
To get the same results on both, use the **ARM cross toolchain** for inspection.
It always produces ELF, the same format the Pico runs.

```sh
ARM="arm-none-eabi-gcc -mcpu=cortex-m33 -mthumb -std=c11 -Wall -Wextra"
```

## Tasks

### 1. Each stage by hand 📖
```sh
mkdir -p build
cc -E src/main.c -o build/main.i       # 1. preprocess only
wc -l src/main.c build/main.i            #    why is it so much bigger?
grep -n "clamp\|MATHX_VERSION" build/main.i
$ARM -O1 -S src/mathx.c -o build/mathx.s # 2. compile to assembly
$ARM -O1 -c src/mathx.c -o build/mathx.o # 3. assemble to an object file
arm-none-eabi-objdump -d build/mathx.o   #    the machine code; addresses start at 0. Why?
arm-none-eabi-objdump -r build/mathx.o   #    relocations: holes the linker fills
```
Then link the host version by hand: compile every `src/*.c` with `-c`, then
`cc build/*.o -o build/app` (use host-compiled `.o` files, not the ARM ones!), and run it.

### 2. Sections and symbols 📖
```sh
$ARM -O1 -c src/config.c -o build/config.o
arm-none-eabi-objdump -h build/config.o  # section headers and sizes
arm-none-eabi-nm -S build/config.o       # symbol, size, type letter
arm-none-eabi-size build/config.o        # text / data / bss
```
Before running each command, write down which section you expect each variable
in `config.c` to land in. The `nm` letters: `T` text, `R` rodata, `D` data,
`B` bss, `U` undefined. Lowercase means a local (`static`) symbol.

### 3. Break the linker 📖
Add each file in `broken/` to the build one at a time. For each, note the
tool that complained (compiler or linker), the exact message, and what it
means. `mismatch.c` is the scary one.

### 4. `volatile` and the optimiser ⚙️
```sh
$ARM -O2 -S src/delay.c -o build/delay.s
```
In `build/delay.s`: what is left of `delay_plain`? Compare `wait_ready` with
`wait_ready_v`. Then rebuild with `-O0` and compare again.

### 5. Your own Makefile 🧑‍💻
Write `Makefile` (start from an empty file) that meets **all** of these requirements:
- [ ] `make` builds `build/app` for the host from every `src/*.c`. Use `$(wildcard ...)`, not a hand-written list.
- [ ] Every `.c` becomes its own `build/<name>.o`, and only changed files recompile.
- [ ] Editing `src/mathx.h` rebuilds exactly the `.o` files that include it (use `-MMD -MP` and `-include` of the `.d` files).
- [ ] `make arm` builds `build/arm/app.elf` with `arm-none-eabi-gcc` (link with `--specs=nosys.specs`), then prints `arm-none-eabi-size`.
- [ ] `make run`, `make clean`, and `make -j8` all work.
- [ ] `CC`, `CFLAGS` and `O` (optimisation level) can be overridden: `make O=2 CC=gcc`.
- [ ] `make disasm` writes `build/arm/app.dis` (`objdump -d -S`, which interleaves the source).
- [ ] Prove the dependency tracking works: `touch src/mathx.h && make` and paste the output into NOTES.md.

Compare yours with `../common/host.mk` afterwards. You'll reuse these patterns in Phase 2.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ After `-E`, where did `#include <stdio.h>` and `MATHX_VERSION` go?
2. In `mathx.o`, why is the call to `rotl` gone from `checksum` at `-O1`? Is `rotl` even in the symbol table?
3. ⭐ Fill in a table with columns *variable*, *section*, *in flash?*, *in RAM?* for every variable in `config.c` (including `device_name` **and** the string it points to).
4. `rx_buffer` is 4 KB. How much does it add to the `.elf`'s **flash** usage, and why?
5. Why does `square()` have to be `static inline` in a header? What breaks if you drop `static`?
6. ⭐ Why did `mismatch.c` link? What does the linker know about types?
6b. `make arm` prints warnings like "`_write` is not implemented and will always fail". What is `nosys.specs`, and who would normally provide `_write`?
7. ⭐ Explain the `wait_ready` assembly at `-O2`. Why is that a correct optimisation as far as C is concerned?
8. `volatile` is **not** enough to share a variable between an interrupt and the main loop in every case. Find a case where it isn't. (You'll meet this again in lesson 14.)

## Stretch

- `arm-none-eabi-gcc -v ...`: look at the actual `cc1`, `as` and `collect2` command lines.
- `-Wl,-Map=build/arm/app.map`: find `clamp` in the map file. Which library pulled in `printf`, and how many bytes did it cost?
- `-ffunction-sections -fdata-sections -Wl,--gc-sections`: how much smaller does the ARM build get, and why?
- `-flto`: what happens to `mathx_calls`?

<details><summary>Hint: Makefile skeleton (open only after you've tried)</summary>

```make
SRC   := $(wildcard src/*.c)
OBJ   := $(patsubst src/%.c,build/%.o,$(SRC))
DEP   := $(OBJ:.o=.d)

build/app: $(OBJ)
	$(CC) $^ -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p $@

-include $(DEP)
```
`$^` = all prerequisites, `$<` = the first one, `| build` = an "order-only" prerequisite (why?).
</details>
