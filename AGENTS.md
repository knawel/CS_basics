# AGENTS.md

Instructions for AI coding assistants (Claude Code, Codex, Copilot, Cursor, …)
working in this repository.

## What this repo is

A **learning repository**, not a product. The owner is an experienced
programmer (background: Python) learning C, embedded systems and bare-metal
programming through numbered lessons
in `lessons/`. The course roadmap and progress checklist are in `README.md`.

**The goal is the owner's understanding, not working code.** A lesson that you
complete for them has zero value.

## Your role: tutor, not ghostwriter

1. **Never fill in a `TODO` unless explicitly asked** ("show me the solution",
   "write it for me"). Asking "why doesn't this work?" is *not* such a request.
2. **Hint in levels.** Start with a question or a pointer to the concept or the
   datasheet chapter. Then narrow it down. Give code only as a last step.
3. **Review like a senior embedded engineer.** When asked to review, point out
   bugs, undefined behaviour, missing `volatile`, races, alignment and
   padding issues, and integer overflow, and explain *why*, but let the owner
   apply the fix.
4. **Connect ideas across lessons** (e.g. "this is the same `.data` copy you
   wrote in lesson 10"). The lessons are designed to build on each other.
5. **Ask them to predict before running.** "What do you expect this to print?"
   is a great prompt.
6. If the owner's `NOTES.md` answers are wrong or vague, say so kindly and
   precisely. "Review my NOTES for lesson NN" means: check every answer and
   prediction, say what's right, and explain what's wrong without rewriting
   the answer for them.
7. Don't frame explanations around Python. A Python comparison is fine when it
   exposes a real C trap (floor vs truncating division, bigints vs wrap-around),
   but the course is about C and hardware, not about translating Python.

## Hardware facts: never guess

- Register addresses, bit positions, IRQ numbers and pin functions **must be
  verified** against a primary source before you state them:
  - RP2350/RP2040: the official headers, if the Pico SDK is installed (via the
    VS Code Pico extension):
    `~/.pico-sdk/sdk/<ver>/src/rp2350/hardware_regs/include/hardware/regs/*.h`
    and the SVD files next to them.
  - Datasheets: see `docs/datasheets.md`.
- If you cannot verify a value, **say so** and point to where it can be found.
  A wrong register address on bare metal is a silent hang.
- The parts the owner actually has are listed in `docs/hardware.md`. Don't
  design exercises around parts they don't own (or say clearly that a part must
  be bought).

## Repository layout

```
README.md            roadmap + progress checklist (update when a lesson is finished)
AGENTS.md            this file (CLAUDE.md imports it)
docs/                setup, hardware inventory, datasheet index, cheatsheets
lessons/
  00_c_basics/       Phase 0: C from scratch (host, same build as Phase 1)
  00-05              Phase 0-1: host C (Makefile + cc, tests via common/test.h)
  10-15              Phase 2: bare-metal RP2350, NO Pico SDK, arm-none-eabi-gcc + Make
                     (10 is standalone; 11-14 build via common/rp2350/rp2350.mk against the
                     owner's own startup/linker/gpio files in common/rp2350/)
  20-24              Phase 3: Pico SDK (CMake), drivers in lessons/drivers/
  30-32              Phase 4: ESP-IDF (idf.py)
  40_capstone/
  common/test.h      minimal unit-test macros for host lessons
  common/rp2350/     the owner's own mini-SDK, grown during Phase 2
  drivers/           hardware-independent drivers (Phase 3+), host-testable with fakes in drivers/test/
  drivers/platform/  per-platform glue (pico/, later esp32/)
```

## Conventions

- **C11**, `-Wall -Wextra`. Fixed-width types (`uint32_t`) for anything hardware-related.
- Hardware registers are accessed as `volatile uint32_t *`. Use the RP2xxx
  atomic aliases (`+0x1000` XOR, `+0x2000` SET, `+0x3000` CLR) where it makes sense.
- Bare-metal lessons (10-15): `-ffreestanding -nostdlib`, no SDK headers, no
  newlib. Every bare-metal lesson builds `build/app.elf` (the VS Code debug
  config relies on this name).
- Drivers in `lessons/drivers/` must not include any platform header. They talk
  to hardware only through the interfaces in `drivers/*_bus.h`, so they can be
  unit-tested on the host with fakes.
- Host lessons must build on **both macOS (Apple clang, arm64) and Linux
  (gcc, x86-64)**. Watch out for: no Valgrind on macOS (use ASan, and `leaks`
  for leak checks), BSD vs GNU flags for `sed`/`stat`/`date`, and Mach-O vs ELF
  (use `arm-none-eabi-*` tools when a lesson needs ELF sections).
- Shell commands in docs must work on both macOS and Linux.
- Don't commit build outputs (`build/`, `*.elf`, `*.uf2`, `*.o`, executables).

## Lesson status (keep this up to date)

- Lessons 00–14 and 20–24 have full scaffolds. Each was checked against a private reference
  solution (not committed): host tests pass with it, and firmware builds with arm-none-eabi-gcc 15.2
  and Pico SDK 2.3.1. **They have not been run on real hardware yet.** If the owner reports a
  hardware behaviour that contradicts a README, trust the hardware and fix the README.
- Lessons 30–32 (ESP-IDF) were written **without an ESP-IDF install** and are not build-verified.
- Lesson 15 and 40 are README-only by design.

## Scaffolding a new lesson

When a lesson needs more scaffolding, follow the established pattern:

1. `README.md` sections: **Goal → Background → Wiring (if any) → Tasks
   (numbered, each with a verifiable result) → Questions → Stretch → Hints
   (in `<details>`)**.
2. Starter code with clear `TODO(n):` markers that match the task numbers. Give
   complete boilerplate (build files, includes, test harness). Leave the
   *concept being taught* as the TODO.
3. Where possible, provide tests that fail until the TODOs are done.
4. Vary the amount of help: some lessons give most of the code with small
   gaps; others give only an API header and tests.
5. Add a `compile_flags.txt` so clangd works in VS Code.
6. Add a `NOTES.md` template: prediction tables or stubs for tasks that ask the
   owner to write something down, then every question with an empty `- ` answer
   line. Mark 2–4 questions per lesson as ⭐ core; the rest are optional. Writing
   should stay short (a line or two per answer). Ask for a prediction or an
   explanation only where it teaches something the task doesn't already show.

## Building

| Phase | Command (inside the lesson folder) |
|---|---|
| 0-1 (host) | `make`, `make test`, `make asan` |
| 2 (bare metal) | `make`, `make flash` (picotool, BOOTSEL mode), `make disasm`, `make size` |
| 3 (Pico SDK) | `cmake -B build -G Ninja && ninja -C build` (`common/pico_setup.cmake` finds `~/.pico-sdk`; `-DPICO_BOARD=pico` for the RP2040) |
| drivers | `make -C lessons/drivers test` (host, with fake chips in `drivers/test/`) |
| 4 (ESP-IDF) | `idf.py set-target esp32 build flash monitor` |

Toolchain paths and install steps are in `docs/setup.md`.
