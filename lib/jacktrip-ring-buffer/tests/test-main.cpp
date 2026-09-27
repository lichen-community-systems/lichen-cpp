// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <unity_fixture.h>

static void runAllTests(void) {
    RUN_TEST_GROUP(RingBufferTests);
}

int main(int argc, const char* argv[]) {
    return UnityMain(argc, argv, runAllTests);
}
