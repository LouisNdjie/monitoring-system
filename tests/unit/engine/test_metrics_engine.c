#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <errno.h>

#include "../../../include/linux_monitor/engine/metrics_engine.h"


static void test_calculateCpuMetrics(void **state) {
    (void) state; // Unused variable

    CpuStat previous = { .user = 100, .nice = 50, .system = 200, .idle = 500, .iowait = 20, .irq = 10, .softirq = 5, .steal = 0 };
    CpuStat current = { .user = 150, .nice = 70, .system = 250, .idle = 600, .iowait = 30, .irq = 15, .softirq = 10, .steal = 0 };

    CpuMetrics metrics;
    int result = calculateCpuMetrics(&previous, &current, &metrics);

    assert_int_equal(result, 0);
    /* total : 1125 - 885 = 240 ; inactif : 630 - 520 = 110 */
    assert_float_equal(metrics.usagePercent, 130.0 / 240.0 * 100.0, 0.01);
}

static void test_calculateCpuMetrics_invalidArguments(void **state) {
    (void) state; // Unused variable

    CpuStat previous = { .user = 100, .nice = 50, .system = 200, .idle = 500, .iowait = 20, .irq = 10, .softirq = 5, .steal = 0 };
    CpuStat current = { .user = 150, .nice = 70, .system = 250, .idle = 600, .iowait = 30, .irq = 15, .softirq = 10, .steal = 0 };

    CpuMetrics metrics;

    // Test with NULL previous
    int result1 = calculateCpuMetrics(NULL, &current, &metrics);
    assert_int_equal(result1, -1);
    assert_int_equal(errno, EINVAL);

    // Test with NULL current
    int result2 = calculateCpuMetrics(&previous, NULL, &metrics);
    assert_int_equal(result2, -1);
    assert_int_equal(errno, EINVAL);

    // Test with NULL metrics
    int result3 = calculateCpuMetrics(&previous, &current, NULL);
    assert_int_equal(result3, -1);
    assert_int_equal(errno, EINVAL);
}
static void test_calculateCpuMetrics_invalidRange(void **state) {
    (void) state; // Unused variable

    CpuStat previous = { .user = 150, .nice = 70, .system = 250, .idle = 600, .iowait = 30, .irq = 15, .softirq = 10, .steal = 0 };
    CpuStat current = { .user = 100, .nice = 50, .system = 200, .idle = 500, .iowait = 20, .irq = 10, .softirq = 5, .steal = 0 };

    CpuMetrics metrics;

    // Cas 1 : le total recule
    assert_int_equal(calculateCpuMetrics(&previous, &current, &metrics), -1);
    assert_int_equal(errno, ERANGE);

    // Cas 2 : le total augmente mais l'inactif diminue
    CpuStat before = { .user = 100, .idle = 500 };
    CpuStat after  = { .user = 300, .idle = 400 };
    assert_int_equal(calculateCpuMetrics(&before, &after, &metrics), -1);
    assert_int_equal(errno, ERANGE);
}

static void test_calculateCpuMetrics_zeroTotal(void **state) {
    (void) state; // Unused variable

    CpuStat previous = { .user = 0, .nice = 0, .system = 0, .idle = 0, .iowait = 0, .irq = 0, .softirq = 0, .steal = 0 };
    CpuStat current = { .user = 0, .nice = 0, .system = 0, .idle = 0, .iowait = 0, .irq = 0, .softirq = 0, .steal = 0 };

    CpuMetrics metrics;

    // Test with zero total difference
    int result = calculateCpuMetrics(&previous, &current, &metrics);
    assert_int_equal(result, -1);
    assert_int_equal(errno, ERANGE);
}

static void test_engine_update(void **state) {
    (void) state;
    CpuStat first  = { .user = 100, .idle = 500 };
    CpuStat second = { .user = 200, .idle = 600 };
    MetricsEngine engine;
    CpuMetrics metrics;

    metricsEngineInit(&engine);
    assert_false(metricsEngineIsReady(&engine));

    assert_int_equal(metricsEngineUpdateCpu(&engine, &first, &metrics), METRICS_INITIALIZING);
    assert_false(metrics.valid);
    assert_true(metricsEngineIsReady(&engine));

    assert_int_equal(metricsEngineUpdateCpu(&engine, &second, &metrics), METRICS_SUCCESS);
    assert_true(metrics.valid);
    assert_float_equal(metrics.usagePercent, 50.0, 0.01);
}

static void test_engine_update_cores(void **state) {
    (void) state;
    CpuStat first[2]  = { { .user = 100, .idle = 500 }, { .user = 100, .idle = 500 } };
    CpuStat second[2] = { { .user = 175, .idle = 525 }, { .user = 125, .idle = 575 } };
    MetricsEngine engine;
    CpuMetrics metrics[2];

    metricsEngineInit(&engine);

    assert_int_equal(metricsEngineUpdateCores(&engine, first, 2, metrics), METRICS_INITIALIZING);
    assert_false(metrics[0].valid);
    assert_false(metrics[1].valid);

    assert_int_equal(metricsEngineUpdateCores(&engine, second, 2, metrics), METRICS_SUCCESS);
    assert_true(metrics[0].valid);
    assert_true(metrics[1].valid);
    assert_float_equal(metrics[0].usagePercent, 75.0, 0.01);
    assert_float_equal(metrics[1].usagePercent, 25.0, 0.01);

    /* Le coeur 0 ne bouge pas, le coeur 1 avance. */
    CpuStat third[2] = { second[0], { .user = 175, .idle = 625 } };
    assert_int_equal(metricsEngineUpdateCores(&engine, third, 2, metrics), METRICS_SUCCESS);
    assert_false(metrics[0].valid);
    assert_true(metrics[1].valid);
    assert_float_equal(metrics[1].usagePercent, 50.0, 0.01);

    /* Le nombre de coeurs change : on repart de zéro. */
    assert_int_equal(metricsEngineUpdateCores(&engine, third, 1, metrics), METRICS_INITIALIZING);
    assert_false(metrics[0].valid);
}

static void test_engine_update_cores_invalid(void **state) {
    (void) state;
    CpuStat stats[1] = { { .user = 100, .idle = 500 } };
    MetricsEngine engine;
    CpuMetrics metrics[1];

    metricsEngineInit(&engine);

    assert_int_equal(metricsEngineUpdateCores(NULL, stats, 1, metrics), METRICS_ERROR);
    assert_int_equal(metricsEngineUpdateCores(&engine, NULL, 1, metrics), METRICS_ERROR);
    assert_int_equal(metricsEngineUpdateCores(&engine, stats, 1, NULL), METRICS_ERROR);
    assert_int_equal(metricsEngineUpdateCores(&engine, stats, 0, metrics), METRICS_ERROR);
    assert_int_equal(metricsEngineUpdateCores(&engine, stats, MAX_CPU_CORES + 1, metrics), METRICS_ERROR);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_calculateCpuMetrics),
        cmocka_unit_test(test_calculateCpuMetrics_invalidArguments),
        cmocka_unit_test(test_calculateCpuMetrics_invalidRange),
        cmocka_unit_test(test_calculateCpuMetrics_zeroTotal),
        cmocka_unit_test(test_engine_update),
        cmocka_unit_test(test_engine_update_cores),
        cmocka_unit_test(test_engine_update_cores_invalid)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
