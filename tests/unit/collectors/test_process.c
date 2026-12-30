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

static void test_calcul_cpu(void **state)
{
    (void)state;
    unsigned long long ticks = (unsigned long long)sysconf(_SC_CLK_TCK);

    process_info_t avant[] = {
        { .pid = 10, .starttime = 1, .utime = 0 },
        { .pid = 20, .starttime = 2, .utime = 0 },
        { .pid = 30, .starttime = 3, .utime = 500 },
    };
    process_info_t apres[] = {
        { .pid = 10, .starttime = 1, .utime = ticks },   /* 1 s de CPU en 2 s */
        { .pid = 20, .starttime = 9, .utime = ticks },   /* PID réutilisé */
        { .pid = 30, .starttime = 3, .utime = 100 },     /* compteur qui recule */
        { .pid = 40, .starttime = 4, .utime = ticks },   /* nouveau processus */
    };

    process_calculer_cpu(avant, 3, apres, 4, 2.0);

    assert_float_equal(apres[0].cpu_pourcent, 50.0, 0.01);
    assert_float_equal(apres[1].cpu_pourcent, 0.0, 0.01);
    assert_float_equal(apres[2].cpu_pourcent, 0.0, 0.01);
    assert_float_equal(apres[3].cpu_pourcent, 0.0, 0.01);
}

static void test_calcul_cpu_invalide(void **state)
{
    (void)state;
    process_info_t avant[] = { { .pid = 10, .starttime = 1 } };
    process_info_t apres[] = { { .pid = 10, .starttime = 1, .utime = 100 } };

    apres[0].cpu_pourcent = 99;
    process_calculer_cpu(avant, 1, apres, 1, 0);
    assert_float_equal(apres[0].cpu_pourcent, 0.0, 0.01);

    apres[0].cpu_pourcent = 99;
    process_calculer_cpu(NULL, 0, apres, 1, 1.0);
    assert_float_equal(apres[0].cpu_pourcent, 0.0, 0.01);

    /* ne doit pas planter */
    process_calculer_cpu(avant, 1, NULL, 0, 1.0);
}
 
int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_lire_mon_processus),
        cmocka_unit_test(test_pid_invalide),
        cmocka_unit_test(test_liste_non_vide),
        cmocka_unit_test(test_calcul_cpu),
        cmocka_unit_test(test_calcul_cpu_invalide) 
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
 