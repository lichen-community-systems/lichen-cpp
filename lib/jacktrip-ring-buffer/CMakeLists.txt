# Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

add_library(jacktrip_ringbuffer INTERFACE)
add_library(jacktrip::ringbuffer ALIAS jacktrip_ringbuffer)

target_include_directories(jacktrip_ringbuffer INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(LICHEN_BUILD_TESTS)
    add_subdirectory(tests)
endif()
