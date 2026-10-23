// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <cstdint>

#include <unity_fixture.h>

#include <utils/callback.hpp>

namespace {

struct Counter {
    int total = 0;

    void add(int amount) {
        total += amount;
    }

    bool isBelow(int limit) {
        return total < limit;
    }

    int addAndReturnTotal(int amount) {
        add(amount);

        return total;
    }
};

struct Reading {
    int64_t value = 0;
};

int lastFreeAmount = 0;

void recordFreeAmount(int amount) {
    lastFreeAmount = amount;
}

void store(Reading& reading, int64_t value) {
    reading.value = value;
}

struct Source {
    struct Callbacks {
        utils::Callback<void(int)> onAmount;
        utils::Callback<bool(int)> isBelow;
    };

    Callbacks callbacks;

    void report(int amount) {
        callbacks.onAmount(amount);
    }
};

}

TEST_GROUP(CallbackTests);

TEST_SETUP(CallbackTests) {
    lastFreeAmount = 0;
}

TEST_TEAR_DOWN(CallbackTests) {}

TEST(CallbackTests, AnUnsetCallbackDoesNothing) {
    utils::Callback<void(int)> callback;

    TEST_ASSERT_FALSE(static_cast<bool>(callback));
    callback(3);
}

TEST(CallbackTests, AnUnsetCallbackReturnsAValueInitializedResult) {
    utils::Callback<bool(int)> callback;

    TEST_ASSERT_FALSE(callback(3));
}

TEST(CallbackTests, ABoundMemberFunctionReceivesItsReceiver) {
    Counter first;
    Counter second;
    Source source;
    source.callbacks.onAmount = utils::bind<&Counter::add>(&second);

    source.report(4);
    source.report(5);

    TEST_ASSERT_TRUE(static_cast<bool>(source.callbacks.onAmount));
    TEST_ASSERT_EQUAL_INT(0, first.total);
    TEST_ASSERT_EQUAL_INT(9, second.total);
}

TEST(CallbackTests, ABoundMemberFunctionReturnsItsResult) {
    Counter counter;
    counter.total = 5;
    Source source;
    source.callbacks.isBelow = utils::bind<&Counter::isBelow>(&counter);

    TEST_ASSERT_TRUE(source.callbacks.isBelow(6));
    TEST_ASSERT_FALSE(source.callbacks.isBelow(5));
}

TEST(CallbackTests, ABoundFunctionNeedsNoReceiver) {
    Source source;
    source.callbacks.onAmount = utils::bind<&recordFreeAmount>();

    source.report(7);

    TEST_ASSERT_EQUAL_INT(7, lastFreeAmount);
}

TEST(CallbackTests, ReferenceArgumentsReachTheFunction) {
    Reading reading;
    utils::Callback<void(Reading&, int64_t)> callback = utils::bind<&store>();

    callback(reading, -42);

    TEST_ASSERT_EQUAL_INT64(-42, reading.value);
}

TEST(CallbackTests, ACallbackThatReturnsNothingDiscardsTheResult) {
    Counter counter;
    utils::Callback<void(int)> callback = utils::bind<&Counter::addAndReturnTotal>(&counter);

    callback(6);

    TEST_ASSERT_EQUAL_INT(6, counter.total);
}

TEST(CallbackTests, ALambdaWithoutCapturesCanUseTheContext) {
    Counter counter;
    utils::Callback<void(int)> callback = {
        [](void* context, int amount) {
            static_cast<Counter*>(context)->add(amount * 2);
        },
        &counter
    };

    callback(3);

    TEST_ASSERT_EQUAL_INT(6, counter.total);
}

TEST_GROUP_RUNNER(CallbackTests) {
    RUN_TEST_CASE(CallbackTests, AnUnsetCallbackDoesNothing);
    RUN_TEST_CASE(CallbackTests, AnUnsetCallbackReturnsAValueInitializedResult);
    RUN_TEST_CASE(CallbackTests, ABoundMemberFunctionReceivesItsReceiver);
    RUN_TEST_CASE(CallbackTests, ABoundMemberFunctionReturnsItsResult);
    RUN_TEST_CASE(CallbackTests, ABoundFunctionNeedsNoReceiver);
    RUN_TEST_CASE(CallbackTests, ReferenceArgumentsReachTheFunction);
    RUN_TEST_CASE(CallbackTests, ACallbackThatReturnsNothingDiscardsTheResult);
    RUN_TEST_CASE(CallbackTests, ALambdaWithoutCapturesCanUseTheContext);
}
