#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../../../include/linux_monitor/collectors/system.h"


static void test_getSystemName(void** state) {
    (void) state; //unused variable

    char* systemName = getSystemName();
    assert_non_null(systemName);
    printf("Sytem Name : %s\n", systemName);
    free(systemName);
}

static void test_getSystemVersion(void** state) {
    (void) state; //unused variable

    char* systemVersion = getSystemVersion();
    assert_non_null(systemVersion);
    printf("Sytem Version: %s\n", systemVersion);
    free(systemVersion);
}

static void test_getKernelVersion(void** state) {
    (void) state; //unused variable

    char* kernelVersion = getKernelVersion();
    assert_non_null(kernelVersion);
    printf("Kernel Version : %s\n", kernelVersion);
    free(kernelVersion);
}
static void test_getSystemAllInfo(void** state) {
    (void) state; //unused variable

    SystemInfo systemInfo;
    int result = getSystemAllInfo(&systemInfo);
    assert_int_equal(result, 0);
    printf("Sytem Info -Name: %s, -Version: %s, -KernelVersion: %s", systemInfo.systenName, systemInfo.systemVersion, systemInfo.kernelVersion);
    free(systemInfo.systemName);
    free(systemInfo.systemVersion);
    free(systemInfo.kernelVersion);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_getSystemName),
        cmocka_unit_test(test_getSystemVersion),
        cmocka_unit_test(test_getKernelVersion),
        cmocka_unit_test(test_getSystemAllInfo)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}