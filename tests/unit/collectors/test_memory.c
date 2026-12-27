
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../../../include/linux_monitor/collectors/memory.h"

// Tester la récupération des informations RAM
static void test_getMemoryAllInfo(void **state)
{
    (void)state;

    MemoryInfo memoryInfo;

    int result = getMemoryAllInfo(&memoryInfo);

    assert_int_equal(result, 0);

    assert_true(memoryInfo.total > 0);
    assert_true(memoryInfo.free <= memoryInfo.total);
    assert_true(memoryInfo.available <= memoryInfo.total);

    assert_true(memoryInfo.used ==
                memoryInfo.total - memoryInfo.available);
    assert_true(memoryInfo.swapFree <= memoryInfo.swapTotal);
    assert_true(memoryInfo.swapUsed == memoryInfo.swapTotal - memoryInfo.swapFree);
}

// Tester le rejet d'un pointeur NULL
static void test_getMemoryAllInfo_null(void **state)
{
    (void)state;

    int result = getMemoryAllInfo(NULL);

    assert_int_equal(result, -1);
}

// Enregistrement et exécution des tests
int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_getMemoryAllInfo),
        cmocka_unit_test(test_getMemoryAllInfo_null)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
