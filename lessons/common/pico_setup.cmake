# pico_setup.cmake: shared setup for the Phase 3 (Pico SDK) lessons.
# Include it BEFORE pico_sdk_import.cmake. It finds the tools that the VS Code
# Pico extension installed in ~/.pico-sdk, so the SDK doesn't try to download them.

set(_PICO_HOME "$ENV{HOME}/.pico-sdk")

if(NOT DEFINED ENV{PICO_SDK_PATH} AND NOT DEFINED PICO_SDK_PATH)
    file(GLOB _sdks "${_PICO_HOME}/sdk/*")
    list(SORT _sdks)
    list(POP_BACK _sdks _sdk)
    set(PICO_SDK_PATH "${_sdk}" CACHE PATH "Pico SDK")
endif()

if(NOT DEFINED picotool_DIR)
    file(GLOB _pt "${_PICO_HOME}/picotool/*/picotool")
    if(_pt)
        list(SORT _pt)
        list(POP_BACK _pt _pt_dir)
        set(picotool_DIR "${_pt_dir}" CACHE PATH "picotool")
    endif()
endif()

if(NOT DEFINED pioasm_DIR)
    file(GLOB _pa "${_PICO_HOME}/tools/*/pioasm")
    if(_pa)
        list(SORT _pa)
        list(POP_BACK _pa _pa_dir)
        set(pioasm_DIR "${_pa_dir}" CACHE PATH "pioasm")
    endif()
endif()

if(NOT DEFINED PICO_TOOLCHAIN_PATH)
    file(GLOB _tc "${_PICO_HOME}/toolchain/*")
    if(_tc)
        list(SORT _tc)
        list(POP_BACK _tc _tc_dir)
        set(PICO_TOOLCHAIN_PATH "${_tc_dir}" CACHE PATH "ARM toolchain")
    endif()
endif()

# Shared drivers (lessons/drivers) and test header
set(DRIVERS_DIR "${CMAKE_CURRENT_LIST_DIR}/../drivers")
