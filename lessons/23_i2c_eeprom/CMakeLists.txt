cmake_minimum_required(VERSION 3.13)
set(PICO_BOARD pico2 CACHE STRING "Board type")
include(../common/pico_setup.cmake)
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)
project(i2c_eeprom C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init()

add_executable(app main.c
    ${DRIVERS_DIR}/eeprom_24lc256.c
    ${DRIVERS_DIR}/logstore.c
    ${DRIVERS_DIR}/platform/pico/i2c_bus_pico.c)
target_include_directories(app PRIVATE ${DRIVERS_DIR} ${DRIVERS_DIR}/platform/pico)
target_compile_options(app PRIVATE -Wall -Wextra)
target_link_libraries(app pico_stdlib hardware_i2c hardware_adc)
pico_enable_stdio_uart(app 1)
pico_add_extra_outputs(app)
