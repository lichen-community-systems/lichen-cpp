// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <atomic>
#include <cstdint>
#include <thread>

#include <unity_fixture.h>
#include <utils/latest-value-slot.hpp>

using namespace utils;

namespace {

struct Record {
    uint64_t sequence = 0;
    uint64_t check = ~0ull;
};

LatestValueSlot<Record> slot;
LatestValueWriter<Record> writer;
LatestValueReader<Record> reader;

Record record(uint64_t sequence) {
    return {sequence, ~sequence};
}

}

TEST_GROUP(LatestValueSlotTests);

TEST_SETUP(LatestValueSlotTests) {
    slot.reset();
    writer.init(&slot);
    reader.init(&slot);
}

TEST_TEAR_DOWN(LatestValueSlotTests) {}

TEST(LatestValueSlotTests, ReadBeforeAnyWriteReturnsEmpty) {
    Record out = record(42);

    TEST_ASSERT_EQUAL(QueueStatus::Empty, reader.read(out));
    TEST_ASSERT_EQUAL_UINT64(42, out.sequence);
}

TEST(LatestValueSlotTests, ReadReturnsNewestWrite) {
    for (uint64_t i = 1; i <= 5; i++) {
        TEST_ASSERT_EQUAL(QueueStatus::Ok, writer.write(record(i)));
    }

    Record out;
    TEST_ASSERT_EQUAL(QueueStatus::Ok, reader.read(out));
    TEST_ASSERT_EQUAL_UINT64(5, out.sequence);
}

TEST(LatestValueSlotTests, SecondReadWithoutWriteReturnsEmpty) {
    writer.write(record(7));

    Record out;
    TEST_ASSERT_EQUAL(QueueStatus::Ok, reader.read(out));
    TEST_ASSERT_EQUAL(QueueStatus::Empty, reader.read(out));
    TEST_ASSERT_EQUAL_UINT64(7, out.sequence);

    writer.write(record(8));
    TEST_ASSERT_EQUAL(QueueStatus::Ok, reader.read(out));
    TEST_ASSERT_EQUAL_UINT64(8, out.sequence);
}

TEST(LatestValueSlotTests, WriterNeverWritesTheReadersBuffer) {
    writer.write(record(1));

    Record out;
    reader.read(out);
    const uint32_t held = reader.front;

    for (uint64_t i = 2; i < 20; i++) {
        writer.write(record(i));
        TEST_ASSERT_NOT_EQUAL(held, writer.back);
        TEST_ASSERT_EQUAL_UINT64(1, slot.values[held].sequence);
    }
}

TEST(LatestValueSlotTests, ResetEmptiesTheSlot) {
    writer.write(record(3));
    slot.reset();
    writer.init(&slot);
    reader.init(&slot);

    Record out;
    TEST_ASSERT_EQUAL(QueueStatus::Empty, reader.read(out));
}

TEST(LatestValueSlotTests, UninitializedEndpointsReturnNotInitialized) {
    LatestValueWriter<Record> unboundWriter;
    LatestValueReader<Record> unboundReader;
    Record out;

    TEST_ASSERT_EQUAL(QueueStatus::NotInitialized, unboundWriter.write(record(1)));
    TEST_ASSERT_EQUAL(QueueStatus::NotInitialized, unboundReader.read(out));
}

TEST(LatestValueSlotTests, ConcurrentReadsAreWholeAndInOrder) {
    constexpr uint64_t NUM_WRITES = 200000;
    std::atomic<bool> done{false};

    std::thread producer([&] {
        for (uint64_t i = 1; i <= NUM_WRITES; i++) {
            writer.write(record(i));
        }

        done.store(true, std::memory_order_release);
    });

    uint64_t last = 0;
    uint64_t numTorn = 0;
    uint64_t numBackward = 0;
    Record out;

    while (true) {
        const bool finished = done.load(std::memory_order_acquire);

        if (reader.read(out) == QueueStatus::Ok) {
            numTorn += out.check != ~out.sequence ? 1 : 0;
            numBackward += out.sequence <= last ? 1 : 0;
            last = out.sequence;
        } else if (finished) {
            break;
        }
    }

    producer.join();

    TEST_ASSERT_EQUAL_UINT64(0, numTorn);
    TEST_ASSERT_EQUAL_UINT64(0, numBackward);
    TEST_ASSERT_EQUAL_UINT64(NUM_WRITES, last);
}

TEST_GROUP_RUNNER(LatestValueSlotTests) {
    RUN_TEST_CASE(LatestValueSlotTests, ReadBeforeAnyWriteReturnsEmpty);
    RUN_TEST_CASE(LatestValueSlotTests, ReadReturnsNewestWrite);
    RUN_TEST_CASE(LatestValueSlotTests, SecondReadWithoutWriteReturnsEmpty);
    RUN_TEST_CASE(LatestValueSlotTests, WriterNeverWritesTheReadersBuffer);
    RUN_TEST_CASE(LatestValueSlotTests, ResetEmptiesTheSlot);
    RUN_TEST_CASE(LatestValueSlotTests, UninitializedEndpointsReturnNotInitialized);
    RUN_TEST_CASE(LatestValueSlotTests, ConcurrentReadsAreWholeAndInOrder);
}
