cmake_minimum_required(VERSION 3.20.0)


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