// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <unity_fixture.h>

#include <jacktrip/WaitFreeRingBuffer.h>

TEST_GROUP(RingBufferTests);

TEST_SETUP(RingBufferTests) {}
TEST_TEAR_DOWN(RingBufferTests) {}

TEST(RingBufferTests, PushAndPop) {
    WaitFreeRingBuffer<int, 8> buf;

    TEST_ASSERT_TRUE(buf.empty());
    TEST_ASSERT_EQUAL_size_t(0, buf.size());
    TEST_ASSERT_EQUAL_size_t(8, buf.capacity());

    TEST_ASSERT_EQUAL_size_t(1, buf.push(10));
    TEST_ASSERT_EQUAL_size_t(1, buf.size());

    int value;
    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(10, value);
    TEST_ASSERT_TRUE(buf.empty());
}

TEST(RingBufferTests, FifoOrder) {
    WaitFreeRingBuffer<int, 4> buf;

    buf.push(1);
    buf.push(2);
    buf.push(3);

    int value;
    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(1, value);
    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(2, value);
    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(3, value);
}

TEST(RingBufferTests, OverrunWhenFull) {
    // The ring buffer's size must be set to capacity + 1,
    // because one slot is used as a sentinel.
    WaitFreeRingBuffer<int, 3> buf;

    // Fill the buffer.
    buf.push(1);
    buf.push(2);

    // This next push will cause an overrun.
    // It should fail, and the buffer should have recorded the overrun.
    TEST_ASSERT_EQUAL_size_t(0, buf.push(3));
    TEST_ASSERT_EQUAL_size_t(1, buf.getOverruns());
}

TEST(RingBufferTests, UnderrunWhenEmpty) {
    WaitFreeRingBuffer<int, 2> buf;

    int value;
    TEST_ASSERT_FALSE(buf.pop(value));
    TEST_ASSERT_EQUAL_size_t(1, buf.getUnderruns());
}

TEST(RingBufferTests, ClearResetsState) {
    WaitFreeRingBuffer<int, 4> buf;

    buf.push(1);
    buf.push(2);
    buf.clear();

    TEST_ASSERT_TRUE(buf.empty());
    TEST_ASSERT_EQUAL_size_t(0, buf.size());
    TEST_ASSERT_EQUAL_size_t(0, buf.getUnderruns());
    TEST_ASSERT_EQUAL_size_t(0, buf.getOverruns());
}

TEST(RingBufferTests, WrapAround) {
    WaitFreeRingBuffer<int, 4> buf;

    buf.push(1);
    buf.push(2);

    int value;
    buf.pop(value);
    buf.pop(value);

    buf.push(3);
    buf.push(4);
    buf.push(5);

    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(3, value);
    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(4, value);
    TEST_ASSERT_TRUE(buf.pop(value));
    TEST_ASSERT_EQUAL_INT(5, value);
}

TEST_GROUP_RUNNER(RingBufferTests) {
    RUN_TEST_CASE(RingBufferTests, PushAndPop);
    RUN_TEST_CASE(RingBufferTests, FifoOrder);
    RUN_TEST_CASE(RingBufferTests, OverrunWhenFull);
    RUN_TEST_CASE(RingBufferTests, UnderrunWhenEmpty);
    RUN_TEST_CASE(RingBufferTests, ClearResetsState);
    RUN_TEST_CASE(RingBufferTests, WrapAround);
}
