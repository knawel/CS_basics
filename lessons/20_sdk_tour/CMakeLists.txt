cmake_minimum_required(VERSION 3.13)

# pico2 = RP2350 (Pico 2). Build for the RP2040 Pico with: cmake -B build-rp2040 -DPICO_BOARD=pico
set(PICO_BOARD pico2 CACHE STRING "Board type")

include(../common/pico_setup.cmake)     # finds ~/.pico-sdk tools (read it)
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)
project(sdk_tour C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init()

add_executable(app main.c)
target_compile_options(app PRIVATE -Wall -Wextra)
target_link_libraries(app pico_stdlib)

pico_enable_stdio_uart(app 1)           # printf → UART0 on GP0/GP1 → your debug probe
pico_enable_stdio_usb(app 0)
pico_add_extra_outputs(app)             # app.uf2, app.bin, app.dis, app.elf.map
