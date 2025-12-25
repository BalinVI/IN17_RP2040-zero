cmake_minimum_required(VERSION 3.13)

set(PICO_SDK_PATH "/home/bve/pico-sdk")
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(RP2040_RF_Detector C CXX ASM)

pico_sdk_init()

set(EXE trx_oled_si5351)

add_executable(${EXE}
    main.c
    IN17.c
)

target_link_libraries(${EXE}
    pico_stdlib
    hardware_i2c
)

pico_enable_stdio_usb(${EXE} 1)
pico_enable_stdio_uart(${EXE} 0)

pico_add_extra_outputs(${EXE})
