#define _POSIX_C_SOURCE 200809L
 
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <cmocka.h>
#include <unistd.h>
 
#include "../../../include/linux_monitor/collectors/process.h"
 
static void test_lire_mon_processus(void **state)
{
    (void)state;
    process_info_t p;
 
    assert_int_equal(process_read((int)getpid(), &p), 0);
    assert_int_equal(p.pid, getpid());
    assert_int_equal(p.ppid, getppid());
    assert_int_equal(p.uid, getuid());
}
 
static void test_pid_invalide(void **state)
{
    (void)state;
    process_info_t p;
 
    assert_int_equal(process_read(-1, &p), -1);
}
 
static void test_liste_non_vide(void **state)
{
    (void)state;
    static process_info_t tab[4096];
 
    assert_true(process_collect(tab, 4096) > 0);
}
 
int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_lire_mon_processus),
        cmocka_unit_test(test_pid_invalide),
        cmocka_unit_test(test_liste_non_vide),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
 