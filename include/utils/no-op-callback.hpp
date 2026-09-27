#pragma once

namespace utils {

    /**
     * @brief A callback that does nothing, for use as a callback's default.
     */
    template<typename... Args>
    void NoOp(Args... args) {
        char expand[] = {0, ((void)args, 0)...}; (void)expand;
    }

}
