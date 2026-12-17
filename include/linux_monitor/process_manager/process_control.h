#ifndef LINUX_MONITOR_PROCESS_MANAGER_H
#define LINUX_MONITOR_PROCESS_MANAGER_H
 
/* Résultat à renvoyer au client */
typedef enum {
    PM_OK = 0,
    PM_INTROUVABLE,
    PM_REFUSE,
    PM_ERREUR
} pm_resultat_t;
 
/*
 * Arrête un processus.
 * starttime  : temps de start du processus affiché (évite un PID réutilisé)
 * client_uid : obtenu avec SO_PEERCRED, jamais envoyé par le client
 * forcer     : 0 = SIGTERM, 1 = SIGKILL
 */
pm_resultat_t process_arreter(int pid, unsigned long long starttime, unsigned int client_uid, int forcer);
 
const char *pm_message(pm_resultat_t r);
 
#endif
 