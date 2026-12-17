#define _POSIX_C_SOURCE 200809L
 
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <cmocka.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
 
#include "linux_monitor/collectors/process.h"
#include "linux_monitor/process_manager/process_control.h"
 
/* Crée un processus enfant qui attend, et lit sa fiche */
static pid_t creer_enfant(process_info_t *p)
{
    pid_t enfant = fork();
    assert_true(enfant >= 0);
    if (enfant == 0) {
        for (;;)
            pause();
    }
    assert_int_equal(process_read((int)enfant, p), 0);
    return enfant;
}
 
/* Vérifie que l'enfant a bien été arrêté par le signal attendu */
static void verifier_signal(pid_t enfant, int signal_attendu)
{
    int statut;
    assert_int_equal(waitpid(enfant, &statut, 0), enfant);
    assert_true(WIFSIGNALED(statut));
    assert_int_equal(WTERMSIG(statut), signal_attendu);
}
 
static void test_sigterm(void **state)
{
    (void)state;
    process_info_t p;
    pid_t enfant = creer_enfant(&p);
 
    assert_int_equal(process_arreter(p.pid, p.starttime, p.uid, 0), PM_OK);
    verifier_signal(enfant, SIGTERM);
}
 
static void test_sigkill(void **state)
{
    (void)state;
    process_info_t p;
    pid_t enfant = creer_enfant(&p);
 
    assert_int_equal(process_arreter(p.pid, p.starttime, p.uid, 1), PM_OK);
    verifier_signal(enfant, SIGKILL);
}
 
static void test_refus(void **state)
{
    (void)state;
    process_info_t p;
    pid_t enfant = creer_enfant(&p);
 
    /* autre utilisateur, processus 1 et programme lui-même */
    assert_int_equal(process_arreter(p.pid, p.starttime, p.uid + 1, 0), PM_REFUSE);
    assert_int_equal(process_arreter(1, 0, 0, 1), PM_REFUSE);
    assert_int_equal(process_arreter((int)getpid(), 0, 0, 1), PM_REFUSE);
    /* mauvais moment de lancement : ce n'est pas le même processus */
    assert_int_equal(process_arreter(p.pid, p.starttime + 1, p.uid, 0), PM_INTROUVABLE);
 
    kill(enfant, SIGKILL);
    verifier_signal(enfant, SIGKILL);
}
 
int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_sigterm),
        cmocka_unit_test(test_sigkill),
        cmocka_unit_test(test_refus),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
 