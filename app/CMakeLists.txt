cmake_minimum_required(VERSION 3.20.0)

# Make custom boards under ../boards discoverable by west/cmake.
list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(
    app
    VERSION 0.1
    DESCRIPTION "Thesis work at BME HVT"
    LANGUAGES C
)


target_sources(
    app
    PRIVATE 
    src/main.c
)

# MAVLink c_library_v2 is header-only; expose its root as an include dir.
target_include_directories(app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/modules/MAVLink/c_library_v2
)