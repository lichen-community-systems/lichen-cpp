# Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

include(LichenCppTesting)

add_executable(jacktrip-ringbuffer-tests
    test-main.cpp
    test-ring-buffer.cpp
)

lichen_configure_test_target(jacktrip-ringbuffer-tests)

target_link_libraries(
    jacktrip-ringbuffer-tests PRIVATE jacktrip::ringbuffer unity::framework)

add_test(NAME RingBufferTests COMMAND jacktrip-ringbuffer-tests -g RingBufferTests)
