#ifndef LINUX_MONITOR_COLLECTORS_PROCESS_H
#define LINUX_MONITOR_COLLECTORS_PROCESS_H
 
// Les informations d'un processus
typedef struct {
    int pid;
    int ppid;
    unsigned int uid;               // propriétaire
    char nom[64];
    char etat;                      // R = actif, S = en attente, Z = zombie...
    unsigned long long utime;       // temps CPU utilisateur
    unsigned long long stime;       // temps CPU noyau
    unsigned long long starttime;   // moment du lancement
    unsigned long memoire_ko;       
    unsigned long long duree_s;     // temps d'exécution en secondes
    double cpu_pourcent;            // rempli par process_calculer_cpu
} process_info_t;
 
//Lit un seul processus. Retourne 0, ou -1 s'il est introuvable. 
int process_read(int pid, process_info_t *p);
 
// Calcule le % CPU entre deux mesures espacées de "secondes" (100 % = un cœur). 
void process_calculer_cpu(const process_info_t avant[], int n_avant,
    process_info_t apres[], int n_apres, double secondes);
 
//Remplit le tableau (max cases). Retourne le nombre de processus, ou -1. 
int process_collect(process_info_t tab[], int max);
 
#endif
 