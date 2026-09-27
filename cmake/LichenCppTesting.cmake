# Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

function(lichen_configure_test_target target)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)

    # Enable sanitizers on compilers that support them.
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(${target} PRIVATE
            -fsanitize=address -fsanitize=undefined)
        target_link_options(${target} PUBLIC
            -fsanitize=address -fsanitize=undefined)
    endif()
endfunction()
