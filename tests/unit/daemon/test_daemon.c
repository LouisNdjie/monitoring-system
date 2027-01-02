#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "linux_monitor/daemon/daemon.h"

static void test_init_valide(void **state) {
    (void) state;
    Daemon daemon;

    assert_int_equal(daemonInit(&daemon, 1), 0);
    assert_int_equal(daemon.intervalSeconds, 1);
    assert_false(metricsEngineIsReady(&daemon.engine));
    daemonDestroy(&daemon);
}

static void test_init_invalide(void **state) {
    (void) state;
    Daemon daemon;

    assert_int_equal(daemonInit(NULL, 1), -1);
    assert_int_equal(daemonInit(&daemon, 0), -1);
}

static Sample sample;   /* trop grand pour la pile */

static void test_collecte(void **state) {
    (void) state;

    assert_int_equal(daemonCollect(&sample), 0);
    assert_true(sample.coreCount > 0);
    assert_true(sample.memoryInfo.total > 0);
    assert_true(sample.processCount > 0);
}

static void test_run(void **state) {
    (void) state;
    Daemon daemon;

    assert_int_equal(daemonInit(&daemon, 1), 0);
    assert_int_equal(daemonRun(&daemon, &sample, 1), 0);
    assert_int_equal(daemonRun(NULL, &sample, 1), -1);
    assert_int_equal(daemonRun(&daemon, NULL, 1), -1);
    assert_int_equal(daemonCollect(NULL), -1);
    daemonDestroy(&daemon);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_init_valide),
        cmocka_unit_test(test_init_invalide),
        cmocka_unit_test(test_collecte),
        cmocka_unit_test(test_run)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}