# Setup: macOS and Linux

| Phase | Needs |
|---|---|
| 1 (host C) | a C compiler, `make`, plus `arm-none-eabi-*` for lesson 04 |
| 2 (bare metal) | `arm-none-eabi-gcc`, `picotool`, `openocd` (Raspberry Pi fork), GDB, a serial terminal |
| 3 (Pico SDK) | Pico SDK, CMake, Ninja |
| 4 (ESP32) | ESP-IDF |

The **Raspberry Pi Pico VS Code extension** installs most of Phases 2–3 for
you (toolchain, SDK, picotool, OpenOCD) into `~/.pico-sdk/`, the same way on
macOS and Linux. That's the recommended route.

---

## 1. Base tools

**macOS**
```sh
xcode-select --install          # clang, make, lldb
brew install cmake ninja tio    # tio = serial terminal
```

**Linux (Debian/Ubuntu)**
```sh
sudo apt install build-essential gdb cmake ninja-build tio git python3
```

## 2. VS Code extensions

Open the repo in VS Code. It will offer the recommended extensions from
`.vscode/extensions.json`:

| Extension | Why |
|---|---|
| `llvm-vs-code-extensions.vscode-clangd` | code completion and errors. Reads each lesson's `compile_flags.txt`. |
| `marus25.cortex-debug` | GDB front end for SWD debugging, with a peripheral register view (SVD) |
| `raspberry-pi.raspberry-pi-pico` | installs the toolchain, SDK, picotool and OpenOCD |
| `espressif.esp-idf-extension` | ESP-IDF install and project tools |
| `ms-vscode.hexeditor` | look at `.bin` files byte by byte |

> clangd and Microsoft's C/C++ extension conflict. The workspace settings turn
> off Microsoft IntelliSense; keep their debugger if you like.

## 3. ARM toolchain and Pico tools

1. In VS Code: open the **Raspberry Pi Pico** sidebar → *New Project* →
   create any throwaway project. This downloads everything into `~/.pico-sdk/`.
2. Put the tools on your `PATH`. Add these lines to `~/.zshrc` (macOS) or `~/.bashrc` (Linux), adjusting the version folders to what `ls ~/.pico-sdk/*/` shows:

```sh
export PICO_SDK_PATH="$HOME/.pico-sdk/sdk/2.3.1"
export PATH="$HOME/.pico-sdk/toolchain/15_2_Rel1/bin:$PATH"
export PATH="$HOME/.pico-sdk/picotool/2.3.1/picotool:$PATH"
export PATH="$HOME/.pico-sdk/openocd/0.12.0+dev:$PATH"
export OPENOCD_SCRIPTS="$HOME/.pico-sdk/openocd/0.12.0+dev/scripts"
```

3. Check:
```sh
arm-none-eabi-gcc --version
arm-none-eabi-gdb --version
picotool version
openocd --version
```

**Alternatives if you don't use the extension:**
- macOS: `brew install --cask gcc-arm-embedded` (the official Arm build). Do **not** use brew's `arm-none-eabi-gcc` formula: it has no C library or `libgcc` multilibs. Use `brew install picotool`.
- Linux: `sudo apt install gcc-arm-none-eabi libnewlib-arm-none-eabi gdb-multiarch`, and build picotool from source.
- OpenOCD must be the **Raspberry Pi fork**: upstream 0.12 has no `target/rp2350.cfg`.

**Linux only: USB permissions** for picotool and the debug probe, without `sudo`:
```sh
sudo tee /etc/udev/rules.d/99-pico.rules >/dev/null <<'EOF'
SUBSYSTEM=="usb", ATTRS{idVendor}=="2e8a", MODE="0666"
EOF
sudo udevadm control --reload && sudo udevadm trigger
sudo usermod -aG dialout "$USER"     # serial ports; log out and back in
```

## 4. RISC-V toolchain (lesson 15, optional)

The Pico extension can install a RISC-V toolchain too. When you create a
project, choose an RP2350 board and select RISC-V. Or on Linux:
`sudo apt install gcc-riscv64-unknown-elf`.

## 5. ESP-IDF (Phase 4)

- **macOS:** install it natively with the ESP-IDF VS Code extension (*Configure
  ESP-IDF Extension* → Express → v5.x). Docker Desktop on macOS **cannot pass
  USB serial devices** into a container, so the devcontainers in `00_warmup`
  can build there but can't flash.
- **Linux:** native install or the devcontainer (`--privileged` gives it USB access).

Use it in a terminal:
```sh
. "$HOME/esp/esp-idf/export.sh"    # path depends on the install method
idf.py --version
```

## 6. Serial terminal

```sh
ls /dev/tty.usbmodem* /dev/cu.usbserial*   # macOS
ls /dev/ttyACM* /dev/ttyUSB*               # Linux
tio -b 115200 /dev/ttyACM0                 # quit: ctrl-t q
```

## 7. Gotchas

- **macOS ships GNU Make 3.81** (from 2006). It works for every Makefile here, but it
  compares timestamps to the **second**: if you save a file and run `make` in the same second,
  it may say "nothing to be done". `brew install make` gives `gmake` 4.x.
- Phase 3 CMake projects include `lessons/common/pico_setup.cmake`, which finds the SDK,
  toolchain, picotool and pioasm in `~/.pico-sdk`, so you don't need the `export` lines for them.
  Without it, the SDK tries to **download** picotool on every fresh configure.

## 8. Optional, but very useful

- **Logic analyzer:** a cheap 8-channel, 24 MHz "Saleae clone" plus PulseView
  (`brew install --cask pulseview` / `sudo apt install pulseview`). Lets you
  *see* I2C, SPI and 595 traffic.
- **Godbolt** (<https://godbolt.org>): compiler `ARM GCC (none)`, flags
  `-mcpu=cortex-m33 -mthumb -O2` to see C turn into assembly instantly.
