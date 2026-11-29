// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#pragma once

#include <optional>

namespace utils {

    /**
     * @brief Records a status unless the accumulator already holds an error.
     *
     * Keeps the first error from a sequence of operations.
     *
     * @param accumulator the status to update, which stays S::Ok until an
     * error is recorded
     * @param status the status to record
     */
    template <typename S>
    void accumulateStatus(S& accumulator, S status) {
        if (accumulator == S::Ok) {
            accumulator = status;
        }
    }

    /**
     * @brief A value, or the status explaining why there is none.
     *
     * Result is [[nodiscard]] so its status cannot be ignored.
     *
     * @tparam T the value type
     * @tparam S the status type, which must have an Ok value
     */
    template <typename T, typename S>
    struct [[nodiscard]] Result {
        /**
         * @brief The value, if the operation succeeded.
         */
        std::optional<T> value;

        /**
         * @brief The operation's status.
         */
        S status;

        /**
         * @brief Records the status in an accumulator and returns the value.
         *
         * @param statusAccumulator the status to update with accumulateStatus()
         * @return the value, or a default-constructed T if there is none
         */
        T extract(S& statusAccumulator) {
            accumulateStatus(statusAccumulator, status);
            return value.value_or(T{});
        }
    };

}
