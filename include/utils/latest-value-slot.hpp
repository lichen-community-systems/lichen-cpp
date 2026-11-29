// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#pragma once

#include <atomic>
#include <cstdint>

#include <utils/queue.hpp>

namespace utils {

/**
 * @brief Holds the newest value that one writer has published for one reader.
 *
 * The slot is a triple buffer. The writer fills a buffer that only it can
 * reach and then exchanges it for the shared middle buffer. The reader
 * exchanges its own buffer for the middle one when a newer value is waiting.
 * Neither side waits for the other, and neither side can reach a buffer the
 * other is using. A value that is overwritten before the reader takes it is
 * never seen.
 *
 * Call reset() before either endpoint is used.
 *
 * @tparam Value the type of value to hold, which must be copy-assignable
 */
template <class Value>
struct LatestValueSlot {
    /**
     * @brief The bits of middle that hold a buffer index.
     */
    static constexpr uint32_t INDEX_MASK = 0x3;

    /**
     * @brief The bit of middle that is set when the middle buffer holds a
     * value the reader has not taken.
     */
    static constexpr uint32_t FRESH = 0x4;

    static_assert(std::atomic<uint32_t>::is_always_lock_free,
        "LatestValueSlot requires a lock-free 32-bit atomic");

    /**
     * @brief The three buffers.
     */
    Value values[3];

    /**
     * @brief The index of the shared middle buffer, combined with FRESH.
     */
    std::atomic<uint32_t> middle{0};

    /**
     * @brief Empties the slot.
     *
     * Must not be called while either endpoint is in use.
     */
    void reset() {
        middle.store(0, std::memory_order_release);
    }
};

/**
 * @brief Publishes values into a LatestValueSlot.
 *
 * Only one writer may use a slot.
 */
template <class Value>
struct LatestValueWriter {
    /**
     * @brief The slot to write to, or nullptr before init() is called.
     */
    LatestValueSlot<Value>* slot = nullptr;

    /**
     * @brief The index of the buffer only this writer can reach.
     */
    uint32_t back = 1;

    /**
     * @brief Initializes the writer.
     *
     * @param valueSlot the slot to write to
     */
    void init(LatestValueSlot<Value>* valueSlot) {
        slot = valueSlot;
        back = 1;
    }

    /**
     * @brief Publishes a value, replacing any value the reader has not taken.
     *
     * Never waits for the reader.
     *
     * @param value the value to publish
     * @return QueueStatus::Ok, or QueueStatus::NotInitialized
     */
    QueueStatus write(const Value& value) {
        if (slot == nullptr) {
            return QueueStatus::NotInitialized;
        }

        slot->values[back] = value;
        back = slot->middle.exchange(back | LatestValueSlot<Value>::FRESH,
            std::memory_order_acq_rel) & LatestValueSlot<Value>::INDEX_MASK;

        return QueueStatus::Ok;
    }
};

/**
 * @brief Takes the newest value from a LatestValueSlot.
 *
 * Only one reader may use a slot.
 */
template <class Value>
struct LatestValueReader {
    /**
     * @brief The slot to read from, or nullptr before init() is called.
     */
    LatestValueSlot<Value>* slot = nullptr;

    /**
     * @brief The index of the buffer only this reader can reach.
     */
    uint32_t front = 2;

    /**
     * @brief Initializes the reader.
     *
     * @param valueSlot the slot to read from
     */
    void init(LatestValueSlot<Value>* valueSlot) {
        slot = valueSlot;
        front = 2;
    }

    /**
     * @brief Takes the newest value if one was published since the last read.
     *
     * Never waits for the writer.
     *
     * @param out set to the newest value, and left unchanged if there is none
     * @return QueueStatus::Ok, QueueStatus::Empty if no value was published
     * since the last read, or QueueStatus::NotInitialized
     */
    QueueStatus read(Value& out) {
        if (slot == nullptr) {
            return QueueStatus::NotInitialized;
        }

        const uint32_t waiting = slot->middle.load(std::memory_order_relaxed);

        if ((waiting & LatestValueSlot<Value>::FRESH) == 0) {
            return QueueStatus::Empty;
        }

        front = slot->middle.exchange(front, std::memory_order_acq_rel) &
            LatestValueSlot<Value>::INDEX_MASK;
        out = slot->values[front];

        return QueueStatus::Ok;
    }
};

}
