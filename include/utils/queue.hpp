// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#pragma once

#include <cstddef>

namespace utils {

/**
 * @brief The result of a queue operation.
 */
enum class QueueStatus {
    Ok,
    Full,
    Empty,
    NotInitialized
};

/**
 * @brief Holds the queue a producer or consumer operates on.
 */
template<class Queue>
struct QueueHolder {
    /**
     * @brief The queue, or nullptr before init() is called.
     */
    Queue* queue = nullptr;

    /**
     * @brief Initializes the holder.
     *
     * @param q the queue to operate on
     */
    void init(Queue* q) {
        queue = q;
    }
};

/**
 * @brief Pushes items into a wait-free queue.
 */
template<class Queue, class Value>
struct QueueProducer : public QueueHolder<Queue> {

    /**
     * @brief Pushes an item into the queue.
     *
     * @param item the item to push
     * @return QueueStatus::Ok, or QueueStatus::Full if the queue has no room
     */
    QueueStatus push(const Value& item) {
        if (!this->queue) {
            return QueueStatus::NotInitialized;
        }

        size_t count = this->queue->push(item);

        return count > 0 ? QueueStatus::Ok : QueueStatus::Full;
    }
};

/**
 * @brief Pops items from a wait-free queue.
 */
template<class Queue, class Value>
struct QueueConsumer : public QueueHolder<Queue> {

    /**
     * @brief Pops the oldest item from the queue.
     *
     * @param out set to the popped item, and left unchanged if the queue is empty
     * @return QueueStatus::Ok, or QueueStatus::Empty if there was nothing to pop
     */
    QueueStatus pop(Value& out) {
        if (!this->queue) {
            return QueueStatus::NotInitialized;
        }

        return this->queue->pop(out) ? QueueStatus::Ok : QueueStatus::Empty;
    }

    /**
     * @brief Pops every item in the queue and keeps the newest.
     *
     * @param out set to the newest item, if there was one
     * @return QueueStatus::Ok, or QueueStatus::Empty if there was nothing to pop
     */
    QueueStatus drain(Value& out) {
        if (!this->queue) {
            return QueueStatus::NotInitialized;
        }

        bool didPopItem = false;
        Value currentValue;
        while (true) {
            QueueStatus s = pop(currentValue);
            if (s == QueueStatus::Empty) {
                break;
            }

            didPopItem = true;
            out = currentValue;
        }

        return didPopItem ? QueueStatus::Ok : QueueStatus::Empty;
    }
};

}
