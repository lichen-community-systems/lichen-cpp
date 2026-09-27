// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <unity_fixture.h>

#include <utils/compatibility.hpp>
#include <utils/no-op-callback.hpp>

namespace {

LICHEN_NODISCARD int identity(int value) {
    return value;
}

}

TEST_GROUP(CompatibilityTests);

TEST_SETUP(CompatibilityTests) {}

TEST_TEAR_DOWN(CompatibilityTests) {}

TEST(CompatibilityTests, ClampLimitsToTheRange) {
    TEST_ASSERT_EQUAL_INT(5, utils::clamp(3, 5, 10));
    TEST_ASSERT_EQUAL_INT(7, utils::clamp(7, 5, 10));
    TEST_ASSERT_EQUAL_INT(10, utils::clamp(20, 5, 10));
}

TEST(CompatibilityTests, NoOpAcceptsAnyArguments) {
    int calls = 0;

    utils::NoOp<>();
    utils::NoOp<>(&calls);
    utils::NoOp<int, const char*>(1, "ignored");

    TEST_ASSERT_EQUAL_INT(0, calls);
}

TEST(CompatibilityTests, NodiscardMacroIsUsable) {
    TEST_ASSERT_EQUAL_INT(1, identity(1));
}

TEST_GROUP_RUNNER(CompatibilityTests) {
    RUN_TEST_CASE(CompatibilityTests, ClampLimitsToTheRange);
    RUN_TEST_CASE(CompatibilityTests, NoOpAcceptsAnyArguments);
    RUN_TEST_CASE(CompatibilityTests, NodiscardMacroIsUsable);
}
