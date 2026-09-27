// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <unity_fixture.h>
#include <utils/queue.hpp>
#include <jacktrip/WaitFreeRingBuffer.h>

using namespace utils;

using TestQueue = WaitFreeRingBuffer<int, 8>;
using TestProducer = QueueProducer<TestQueue, int>;
using TestConsumer = QueueConsumer<TestQueue, int>;

TEST_GROUP(QueueTests);

TEST_SETUP(QueueTests) {}

TEST_TEAR_DOWN(QueueTests) {}

TEST(QueueTests, WriterPushSucceedsWhenSpace) {
    TestQueue queue;
    TestProducer producer;
    producer.init(&queue);

    int s = 1;
    TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(s));
}

TEST(QueueTests, WriterPushReturnsFullWhenFull) {
    TestQueue queue;
    TestProducer producer;
    producer.init(&queue);

    int s = 0;

    for (size_t i = 0; i < queue.capacity() - 1; i++) {
        s = static_cast<int>(i);
        TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(s));
    }

    s = 999;
    TEST_ASSERT_EQUAL(QueueStatus::Full, producer.push(s));
}

TEST(QueueTests, WriterPushReturnsNotInitializedWhenUninit) {
    TestProducer producer;
    int s = 0;
    TEST_ASSERT_EQUAL(QueueStatus::NotInitialized, producer.push(s));
}

TEST(QueueTests, ReaderDrainEmptyReturnsEmpty) {
    TestQueue queue;
    TestConsumer consumer;
    consumer.init(&queue);

    int out = 0;
    TEST_ASSERT_EQUAL(QueueStatus::Empty, consumer.drain(out));
}

TEST(QueueTests, ReaderDrainReturnsNewest) {
    TestQueue queue;
    TestProducer producer;
    producer.init(&queue);

    TestConsumer consumer;
    consumer.init(&queue);

    int s1 = 10;
    int s2 = 20;

    TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(s1));
    TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(s2));

    int out = 0;
    TEST_ASSERT_EQUAL(QueueStatus::Ok, consumer.drain(out));
    TEST_ASSERT_EQUAL_INT(20, out);
}

TEST(QueueTests, ReaderDrainDiscardsIntermediates) {
    TestQueue queue;
    TestProducer producer;
    producer.init(&queue);

    TestConsumer consumer;
    consumer.init(&queue);

    for (int i = 0; i < 5; i++) {
        int s = i;
        TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(s));
    }

    int out = 0;
    TEST_ASSERT_EQUAL(QueueStatus::Ok, consumer.drain(out));
    TEST_ASSERT_EQUAL_INT(4, out);
}

TEST(QueueTests, ReaderDrainReturnsNotInitializedWhenUninit) {
    TestConsumer consumer;
    int out = 0;
    TEST_ASSERT_EQUAL(QueueStatus::NotInitialized, consumer.drain(out));
}

TEST(QueueTests, DrainReturnsLastOfMultiplePushes) {
    TestQueue queue;
    TestProducer producer;
    producer.init(&queue);

    TestConsumer consumer;
    consumer.init(&queue);

    for (int i = 0; i < 7; i++) {
        int s = 1000 + i;
        TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(s));
    }

    int out = 0;
    TEST_ASSERT_EQUAL(QueueStatus::Ok, consumer.drain(out));
    TEST_ASSERT_EQUAL_INT(1006, out);

    int out2 = 0;
    TEST_ASSERT_EQUAL(QueueStatus::Empty, consumer.drain(out2));
}

TEST(QueueTests, ReaderPopReturnsItemsInOrder) {
    TestQueue queue;
    TestProducer producer;
    producer.init(&queue);

    TestConsumer consumer;
    consumer.init(&queue);

    for (int i = 1; i <= 3; i++) {
        TEST_ASSERT_EQUAL(QueueStatus::Ok, producer.push(i));
    }

    int out = 0;

    for (int i = 1; i <= 3; i++) {
        TEST_ASSERT_EQUAL(QueueStatus::Ok, consumer.pop(out));
        TEST_ASSERT_EQUAL_INT(i, out);
    }

    TEST_ASSERT_EQUAL(QueueStatus::Empty, consumer.pop(out));
}

TEST(QueueTests, ReaderPopEmptyLeavesValueAndReturnsEmpty) {
    TestQueue queue;
    TestConsumer consumer;
    consumer.init(&queue);

    int out = 42;
    TEST_ASSERT_EQUAL(QueueStatus::Empty, consumer.pop(out));
    TEST_ASSERT_EQUAL_INT(42, out);
}

TEST(QueueTests, ReaderPopUninitializedReturnsNotInitialized) {
    TestConsumer consumer;
    int out = 0;
    TEST_ASSERT_EQUAL(QueueStatus::NotInitialized, consumer.pop(out));
}

TEST_GROUP_RUNNER(QueueTests) {
    RUN_TEST_CASE(QueueTests, WriterPushSucceedsWhenSpace);
    RUN_TEST_CASE(QueueTests, WriterPushReturnsFullWhenFull);
    RUN_TEST_CASE(QueueTests, WriterPushReturnsNotInitializedWhenUninit);
    RUN_TEST_CASE(QueueTests, ReaderPopReturnsItemsInOrder);
    RUN_TEST_CASE(QueueTests, ReaderPopEmptyLeavesValueAndReturnsEmpty);
    RUN_TEST_CASE(QueueTests, ReaderPopUninitializedReturnsNotInitialized);
    RUN_TEST_CASE(QueueTests, ReaderDrainEmptyReturnsEmpty);
    RUN_TEST_CASE(QueueTests, ReaderDrainReturnsNewest);
    RUN_TEST_CASE(QueueTests, ReaderDrainDiscardsIntermediates);
    RUN_TEST_CASE(QueueTests, ReaderDrainReturnsNotInitializedWhenUninit);
    RUN_TEST_CASE(QueueTests, DrainReturnsLastOfMultiplePushes);
}
