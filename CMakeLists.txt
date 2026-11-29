# Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

cmake_minimum_required(VERSION 3.21)

project(lichen_cpp
    VERSION 0.1.0
    DESCRIPTION "Lichen C++ utility libraries"
    LANGUAGES CXX
)

add_library(lichen_cpp INTERFACE)
add_library(lichen::cpp ALIAS lichen_cpp)

target_include_directories(lichen_cpp INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(lichen_cpp INTERFACE cxx_std_17)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

if(PROJECT_IS_TOP_LEVEL)
    option(LICHEN_BUILD_TESTS "Build the lichen-cpp unit tests" ON)
else()
    set(LICHEN_BUILD_TESTS OFF)
endif()

if(LICHEN_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(lib/jacktrip-ring-buffer)
target_link_libraries(lichen_cpp INTERFACE jacktrip::ringbuffer)

if(LICHEN_BUILD_TESTS)
    add_subdirectory(tests)
endif()
