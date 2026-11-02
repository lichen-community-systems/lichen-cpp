// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <cmath>
#include <limits>

#include <unity_fixture.h>

#include <utils/math.hpp>

TEST_GROUP(MathTests);

TEST_SETUP(MathTests) {}

TEST_TEAR_DOWN(MathTests) {}

TEST(MathTests, ClampOrLimitsToTheRange) {
    TEST_ASSERT_EQUAL_FLOAT(0.0f, utils::clampOr(-0.5f, 0.0f, 1.0f, 0.25f));
    TEST_ASSERT_EQUAL_FLOAT(0.5f, utils::clampOr(0.5f, 0.0f, 1.0f, 0.25f));
    TEST_ASSERT_EQUAL_FLOAT(1.0f, utils::clampOr(1.5f, 0.0f, 1.0f, 0.25f));
}

TEST(MathTests, ClampOrReturnsTheFallbackForNaN) {
    TEST_ASSERT_EQUAL_FLOAT(0.25f,
        utils::clampOr(std::numeric_limits<float>::quiet_NaN(), 0.0f, 1.0f, 0.25f));
    TEST_ASSERT_EQUAL_DOUBLE(-1.0,
        utils::clampOr(std::nan(""), -2.0, 2.0, -1.0));
}

TEST(MathTests, ClampOrLimitsInfinities) {
    const float infinity = std::numeric_limits<float>::infinity();

    TEST_ASSERT_EQUAL_FLOAT(1.0f, utils::clampOr(infinity, 0.0f, 1.0f, 0.25f));
    TEST_ASSERT_EQUAL_FLOAT(0.0f, utils::clampOr(-infinity, 0.0f, 1.0f, 0.25f));
}

TEST_GROUP_RUNNER(MathTests) {
    RUN_TEST_CASE(MathTests, ClampOrLimitsToTheRange);
    RUN_TEST_CASE(MathTests, ClampOrReturnsTheFallbackForNaN);
    RUN_TEST_CASE(MathTests, ClampOrLimitsInfinities);
}
