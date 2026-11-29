// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#pragma once

#include <type_traits>

#include <utils/compatibility.hpp>

namespace utils {

/**
 * @brief Clamps a value between min and max. If it is NaN, fallback is returned.
 *
 * @param value the value to clamp
 * @param min the low end of the range
 * @param max the high end of the range
 * @param fallback the fallback if value is NaN
 * @return the clamped value
 */
template <typename T>
constexpr T clampOr(T value, T min, T max, T fallback) {
    static_assert(std::is_floating_point_v<T>, "clampOr only supports floating point values");

    const T clamped = clamp(value, min, max);

    return value == value ? clamped : fallback;
}

}
