cmake_minimum_required(VERSION 3.13)

include (pico_sdk_import.cmake)

project(buzz C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(buzz main.c)

pico_enable_stdio_usb(buzz 1)
pico_enable_stdio_uart(buzz 1)

pico_add_extra_outputs(buzz)

target_link_libraries(buzz pico_stdlib)