#define _POSIX_C_SOURCE 200809L
 
#include <errno.h>
#include <signal.h>
#include <unistd.h>
 
#include "linux_monitor/collectors/process.h"
#include "linux_monitor/process_manager/process_control.h"
 
pm_resultat_t process_arreter(int pid, unsigned long long starttime,
    unsigned int client_uid, int forcer)
{
    // on protège init et le démon lui-même 
    if (pid <= 1 || pid == (int)getpid())
        return PM_REFUSE;
 
    process_info_t p;
    if (process_read(pid, &p) != 0 || p.starttime != starttime)
        return PM_INTROUVABLE;
 
    //pour que seul root et le propriétaire puissent tout arrêter
    if (client_uid != 0 && client_uid != p.uid)
        return PM_REFUSE;
 
    if (kill(pid, forcer ? SIGKILL : SIGTERM) == 0)
        return PM_OK;
 
    if (errno == ESRCH)
        return PM_INTROUVABLE;
    if (errno == EPERM)
        return PM_REFUSE;
    return PM_ERREUR;
}
 
const char *pm_message(pm_resultat_t r)
{
    switch (r) {
    case PM_OK:          return "Signal envoyé";
    case PM_INTROUVABLE: return "Processus introuvable";
    case PM_REFUSE:      return "Permission refusée";
    default:             return "Erreur";
    }
}
 