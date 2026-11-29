// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#pragma once

#include <algorithm>

// Workarounds for compilers older than C++17.

// [[nodiscard]] is not available prior to C++17, so omit it.
#if (defined(_MSVC_LANG) ? _MSVC_LANG : __cplusplus) >= 201703L
    #define LICHEN_HAS_CPP17 1
#else
    #define LICHEN_HAS_CPP17 0
#endif

#ifndef LICHEN_NODISCARD
    #if LICHEN_HAS_CPP17
        #define LICHEN_NODISCARD [[nodiscard]]
    #else
        #define LICHEN_NODISCARD
    #endif
#endif

namespace utils {

/**
 * @brief Returns v limited to the range from lo to hi.
 *
 * Uses std::clamp when C++17 is available, and an equivalent otherwise.
 */
template <typename T>
constexpr const T& clamp(const T& v, const T& lo, const T& hi) {
#if LICHEN_HAS_CPP17
    return std::clamp(v, lo, hi);
#else
    return (v < lo) ? lo : (hi < v) ? hi : v;
#endif
}

}
