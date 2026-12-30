#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <pthread.h>

#include "../../../include/linux_monitor/core/metrics.h"

#define ITERATIONS 10000

static void test_write_read(void **state) {
    (void) state;
    SharedMetrics shared;
    SystemMetrics in = { .cpu = { 42.0, true }, .coreCount = 1 };
    SystemMetrics out;

    assert_int_equal(sharedMetricsInit(&shared), 0);
    assert_int_equal(sharedMetricsWrite(&shared, &in), 0);
    assert_int_equal(sharedMetricsRead(&shared, &out), 0);
    assert_float_equal(out.cpu.usagePercent, 42.0, 0.01);
    assert_true(out.cpu.valid);
    assert_int_equal(out.coreCount, 1);
    sharedMetricsDestroy(&shared);
}

static void test_null(void **state) {
    (void) state;
    SharedMetrics shared;
    SystemMetrics metrics = {0};

    assert_int_equal(sharedMetricsInit(NULL), -1);
    assert_int_equal(sharedMetricsInit(&shared), 0);
    assert_int_equal(sharedMetricsWrite(NULL, &metrics), -1);
    assert_int_equal(sharedMetricsWrite(&shared, NULL), -1);
    assert_int_equal(sharedMetricsRead(NULL, &metrics), -1);
    assert_int_equal(sharedMetricsRead(&shared, NULL), -1);
    sharedMetricsDestroy(&shared);
}

/* Écrit des copies dans lesquelles tous les cœurs ont la même valeur. */
static void *writer(void *arg) {
    SharedMetrics *shared = arg;
    SystemMetrics metrics = { .coreCount = MAX_CPU_CORES };

    for (int i = 0; i < ITERATIONS; i++) {
        for (size_t c = 0; c < MAX_CPU_CORES; c++)
            metrics.cores[c].usagePercent = i % 100;
        sharedMetricsWrite(shared, &metrics);
    }
    return NULL;
}

static void test_concurrent_access(void **state) {
    (void) state;
    SharedMetrics shared;
    SystemMetrics snapshot;
    pthread_t thread;
    int torn = 0;

    assert_int_equal(sharedMetricsInit(&shared), 0);
    assert_int_equal(pthread_create(&thread, NULL, writer, &shared), 0);

    for (int i = 0; i < ITERATIONS; i++) {
        sharedMetricsRead(&shared, &snapshot);
        for (size_t c = 1; c < MAX_CPU_CORES; c++)
            if (snapshot.cores[c].usagePercent != snapshot.cores[0].usagePercent)
                torn++;
    }

    assert_int_equal(pthread_join(thread, NULL), 0);
    sharedMetricsDestroy(&shared);
    assert_int_equal(torn, 0);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_write_read),
        cmocka_unit_test(test_null),
        cmocka_unit_test(test_concurrent_access)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}