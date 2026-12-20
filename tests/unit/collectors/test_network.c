#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <inttypes.h>
#include <cmocka.h>

#include "../../../include/linux_monitor/collectors/network.h"

static void test_collect_network_metrics_invalid_params(void **state) {
    (void) state;
    
    NetworkMetrics metrics[MAX_NETWORK_INTERFACES];
    size_t count = 0;

    assert_int_equal(collect_network_metrics(NULL, MAX_NETWORK_INTERFACES, &count), -1);

    assert_int_equal(collect_network_metrics(metrics, MAX_NETWORK_INTERFACES, NULL), -1);

    assert_int_equal(collect_network_metrics(metrics, 0, &count), -1);
}

static void test_collect_network_metrics_success(void **state) {
    (void) state;

    NetworkMetrics metrics[MAX_NETWORK_INTERFACES];
    size_t count = 0;

    int result = collect_network_metrics(metrics, MAX_NETWORK_INTERFACES, &count);

    assert_int_equal(result, 0);          
    assert_true(count > 0);               
    assert_non_null(metrics[0].interface_name);

    printf("Collected %zu network interfaces:\n", count);
    for (size_t i = 0; i < count; i++) {
        printf("Interface: %s, RX Bytes: %" PRIu64 ", TX Bytes: %" PRIu64 "\n",
               metrics[i].interface_name,
               metrics[i].rx_bytes,
               metrics[i].tx_bytes);
    }
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_collect_network_metrics_invalid_params),
        cmocka_unit_test(test_collect_network_metrics_success),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}