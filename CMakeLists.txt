cmake_minimum_required(VERSION 3.10)

project(
    kbase
    VERSION 0.0.0
    DESCRIPTION "kBASE - library for base16/32/64 and etc"
    HOMEPAGE_URL https://github.com/KonstantIMP/kbase
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_library(${PROJECT_NAME} INTERFACE)
target_include_directories(${PROJECT_NAME} INTERFACE ./include/)

add_subdirectory(./tests/)

