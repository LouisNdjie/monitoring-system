#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include<cmocka.h>
#include "../../../include/linux_monitor/collectors/disk.h"

static void test_get_disk_info(void** state) {
    (void) state; //unused variable

    disk_info_t info;
    int result = get_disk_info("/", &info);
    assert_int_equal(result, 0);
    assert_true(info.total_bytes > 0);
    assert_true(info.used_bytes > 0);
    assert_true(info.available_bytes > 0);
    assert_true(info.usage_percent >= 0.0f && info.usage_percent <= 100.0f);

    printf("Disk Info - Total Bytes: %lu, Used Bytes: %lu, Available Bytes: %lu, Usage Percent: %.2f%%\n",
           info.total_bytes, info.used_bytes, info.available_bytes, info.usage_percent);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_get_disk_info)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
