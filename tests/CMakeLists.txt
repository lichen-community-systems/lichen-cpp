# Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

include(LichenCppTesting)

if(NOT DEFINED UNITY_DIR)
    set(UNITY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../lib/unity"
        CACHE PATH "Path to the Unity test framework")
endif()

if(NOT EXISTS ${UNITY_DIR}/CMakeLists.txt)
    message(FATAL_ERROR
        "Unity not found at ${UNITY_DIR}. Add it as a submodule or pass -DUNITY_DIR=...")
endif()

set(UNITY_SUPPORT_INT64 ON CACHE BOOL "" FORCE)
set(UNITY_EXTENSION_FIXTURE ON CACHE BOOL "" FORCE)
add_subdirectory(${UNITY_DIR} unity)
target_compile_definitions(unity PUBLIC UNITY_INCLUDE_DOUBLE)

# Each test-*.cpp registers a fixture group, test-main.cpp is the
# shared runner.
file(GLOB LICHEN_TEST_SOURCES CONFIGURE_DEPENDS "test-*.cpp")
add_executable(lichen-cpp-tests ${LICHEN_TEST_SOURCES})

target_compile_features(lichen-cpp-tests PRIVATE cxx_std_20)

find_package(Threads REQUIRED)

target_link_libraries(lichen-cpp-tests PRIVATE
    lichen::cpp
    unity::framework
    Threads::Threads
)

lichen_configure_test_target(lichen-cpp-tests)

add_test(NAME ResultTests COMMAND lichen-cpp-tests -g ResultTests)
add_test(NAME CompatibilityTests COMMAND lichen-cpp-tests -g CompatibilityTests)
add_test(NAME QueueTests COMMAND lichen-cpp-tests -g QueueTests)
add_test(NAME LatestValueSlotTests COMMAND lichen-cpp-tests -g LatestValueSlotTests)
add_test(NAME CallbackTests COMMAND lichen-cpp-tests -g CallbackTests)
