// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#pragma once

#include <type_traits>

namespace utils {

    /**
     * @brief A non-owning, type-erased callable with a fixed signature,
     * stored as a function pointer and a context pointer.
     *
     * Callback is an allocation-free alternative to std::function, for code
     * that cannot use the heap.
     *
     * A callback does not own its context or extend its lifetime, so the
     * bound object must outlive every copy of the callback.
     *
     * Invoking an empty callback is a no-op that returns a value-initialized
     * Result. A callback with a void Result can bind a function that returns
     * a value, and discards that value.
     *
     * @tparam Signature the function type, such as void(int64_t)
     */
    template <typename Signature>
    struct Callback;

    template <typename Result, typename... Args>
    struct Callback<Result(Args...)> {
        /**
         * @brief The trampoline to invoke or null if the callback is empty.
         */
        Result (*function)(void* context, Args... args) = nullptr;

        /**
         * @brief The bound object, or null for a free function or empty callback.
         */
        void* context = nullptr;

        /**
         * @brief Invokes the trampoline with the context pointer and arguments.
         *
         * @return the bound function's result, or a value-initialized Result
         * if the callback is empty
         */
        Result operator()(Args... args) const {
            if (function == nullptr) {
                return Result();
            }

            return function(context, args...);
        }

        /**
         * @brief Returns whether the callback is bound to a function.
         */
        explicit operator bool() const {
            return function != nullptr;
        }

        /**
         * @brief Returns a callback that invokes a member function on an object.
         *
         * @tparam method the member function pointer
         * @param receiver the object to invoke the member function on, which
         * must outlive the callback
         */
        template <auto method, typename Receiver>
        static constexpr Callback toMethod(Receiver* receiver) {
            return {
                [](void* boundReceiver, Args... args) -> Result {
                    Receiver* target = static_cast<Receiver*>(boundReceiver);

                    if constexpr (std::is_void<Result>::value) {
                        (target->*method)(args...);
                    } else {
                        return (target->*method)(args...);
                    }
                },
                receiver
            };
        }

        /**
         * @brief Returns a callback that invokes a free function or a static
         * member function with a null context.
         *
         * @tparam target the function pointer, such as &onEvent
         */
        template <auto target>
        static constexpr Callback toFunction() {
            return {
                [](void*, Args... args) -> Result {
                    if constexpr (std::is_void<Result>::value) {
                        target(args...);
                    } else {
                        return target(args...);
                    }
                },
                nullptr
            };
        }
    };

    /**
     * @brief A member function pointer and an object pointer, which convert
     * to a Callback of whatever signature the assignment or parameter
     * requires.
     *
     * Returned by bind() so that the callback's signature is deduced from
     * its destination rather than written out. The conversion fails to
     * compile if the member function cannot be invoked with that signature's
     * arguments.
     */
    template <auto method, typename Receiver>
    struct MethodBinding {
        /**
         * @brief The object to invoke the member function on.
         */
        Receiver* receiver;

        template <typename Signature>
        constexpr operator Callback<Signature>() const {
            return Callback<Signature>::template toMethod<method>(receiver);
        }
    };

    /**
     * @brief A function pointer, which converts to a Callback of whatever
     * signature the assignment or parameter requires.
     *
     * Returned by bind(). The conversion fails to compile if the function
     * cannot be invoked with that signature's arguments.
     */
    template <auto target>
    struct FunctionBinding {
        template <typename Signature>
        constexpr operator Callback<Signature>() const {
            return Callback<Signature>::template toFunction<target>();
        }
    };

    /**
     * @brief Binds a member function to an object, for conversion to a
     * Callback.
     *
     * For example, callbacks.onFault = utils::bind<&Reporter::showFault>(this).
     *
     * @tparam method the member function pointer
     * @param receiver the object to invoke the member function on, which must
     * outlive every callback converted from the binding
     */
    template <auto method, typename Receiver>
    constexpr MethodBinding<method, Receiver> bind(Receiver* receiver) {
        return {receiver};
    }

    /**
     * @brief Binds a free function or a static member function to a Callback.
     *
     * @tparam target the function pointer
     */
    template <auto target>
    constexpr FunctionBinding<target> bind() {
        return {};
    }

}
