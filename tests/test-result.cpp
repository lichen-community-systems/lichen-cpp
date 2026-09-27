// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <cstdint>
#include <optional>

#include <unity_fixture.h>

#include <utils/result.hpp>

namespace {

enum class Status : uint8_t {
    Ok,
    Failed,
    Other,
};

}

TEST_GROUP(ResultTests);

TEST_SETUP(ResultTests) {}

TEST_TEAR_DOWN(ResultTests) {}

TEST(ResultTests, ExtractReturnsTheValueAndKeepsOk) {
    Status status = Status::Ok;
    utils::Result<int, Status> result{42, Status::Ok};

    TEST_ASSERT_EQUAL_INT(42, result.extract(status));
    TEST_ASSERT_EQUAL_INT(static_cast<int>(Status::Ok), static_cast<int>(status));
}

TEST(ResultTests, ExtractReturnsADefaultWhenThereIsNoValue) {
    Status status = Status::Ok;
    utils::Result<int, Status> result{std::nullopt, Status::Failed};

    TEST_ASSERT_EQUAL_INT(0, result.extract(status));
    TEST_ASSERT_EQUAL_INT(static_cast<int>(Status::Failed), static_cast<int>(status));
}

TEST(ResultTests, AccumulateKeepsTheFirstError) {
    Status status = Status::Ok;

    utils::accumulateStatus(status, Status::Failed);
    utils::accumulateStatus(status, Status::Other);

    TEST_ASSERT_EQUAL_INT(static_cast<int>(Status::Failed), static_cast<int>(status));
}

TEST_GROUP_RUNNER(ResultTests) {
    RUN_TEST_CASE(ResultTests, ExtractReturnsTheValueAndKeepsOk);
    RUN_TEST_CASE(ResultTests, ExtractReturnsADefaultWhenThereIsNoValue);
    RUN_TEST_CASE(ResultTests, AccumulateKeepsTheFirstError);
}
