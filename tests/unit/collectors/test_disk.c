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

static void test_get_disk_count(void** state) {
    (void) state; //unused variable

    unsigned int count = get_disk_count();
    assert_true(count > 0);
    printf("Disk Count: %u\n", count);
}
static void test_get_disk_info_by_index(void **state) {
    (void) state; // unused

    unsigned int count = get_disk_count();
    assert_true(count > 0);

    for (unsigned int i = 0; i < count; i++) {
        disk_info_t info;
        int result = get_disk_info_by_index(i, &info);
        assert_int_equal(result, 0);

        // Cohérence : used + available ne peut pas dépasser total
        assert_true(info.used_bytes + info.available_bytes <= info.total_bytes);
        assert_true(info.usage_percent >= 0.0f && info.usage_percent <= 100.0f);

        printf("Disk %u - Total: %lu, Used: %lu, Available: %lu, Usage: %.2f%%\n",
               i, (unsigned long) info.total_bytes, (unsigned long) info.used_bytes,
               (unsigned long) info.available_bytes, info.usage_percent);
    }

    // Un index hors limites doit échouer proprement
    disk_info_t dummy;
    assert_int_equal(get_disk_info_by_index(count, &dummy), -1);

    // Un pointeur NULL doit être refusé
    assert_int_equal(get_disk_info_by_index(0, NULL), -1);
}

static void test_get_disk_name_by_index(void **state) {
    (void) state; // unused

    unsigned int count = get_disk_count();
    assert_true(count > 0);

    for (unsigned int i = 0; i < count; i++) {
        char *name = get_disk_name_by_index(i);
        assert_non_null(name);
        printf("Disk %u Name: %s\n", i, name);
        free(name); // Libération de la mémoire allouée
    }

    // Un index hors limites doit retourner NULL
    assert_null(get_disk_name_by_index(count));
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_get_disk_info),
        cmocka_unit_test(test_get_disk_count),
        cmocka_unit_test(test_get_disk_info_by_index),
        cmocka_unit_test(test_get_disk_name_by_index)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
