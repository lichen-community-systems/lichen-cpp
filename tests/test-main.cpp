// Copyright 2026 Lichen Community Systems Worker Cooperative Canada. Licensed under the MIT License.

#include <unity_fixture.h>

static void runAllTests(void) {
    RUN_TEST_GROUP(ResultTests);
    RUN_TEST_GROUP(CompatibilityTests);
    RUN_TEST_GROUP(MathTests);
    RUN_TEST_GROUP(QueueTests);
    RUN_TEST_GROUP(LatestValueSlotTests);
    RUN_TEST_GROUP(CallbackTests);
}

int main(int argc, const char* argv[]) {
    return UnityMain(argc, argv, runAllTests);
}
