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

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_init_valide),
        cmocka_unit_test(test_init_invalide)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}