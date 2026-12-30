#define _POSIX_C_SOURCE 200809L
 
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
 
#include "linux_monitor/collectors/process.h"
 
//lecture de /proc/[pid]/stat 

static int lire_stat(process_info_t *p)
{
    char chemin[256];
    snprintf(chemin, sizeof(chemin), "/proc/%d/stat", p->pid);  
 
    FILE *proc = fopen(chemin, "r"); 
    if (proc == NULL)
        return -1;
 
    char tampon[1024];
    if (fgets(tampon, sizeof(tampon), proc) == NULL) {
        fclose(proc);
        return -1;
    }
    fclose(proc);
 
    char *premiereparenthese = strchr(tampon, '(');
    char *derniereparenthese = strrchr(tampon, ')');
    if (premiereparenthese == NULL || derniereparenthese == NULL ||
        derniereparenthese <= premiereparenthese)   
        return -1;
 
    char nom[64];
    size_t size_nom = derniereparenthese - (premiereparenthese + 1);
    if (size_nom >= sizeof(nom))
        size_nom = sizeof(nom) - 1;
    memcpy(nom, premiereparenthese + 1, size_nom);
    nom[size_nom] = '\0';
    strcpy(p->nom, nom);
 
    // état, PPID et temps CPU, après la dernière parenthèse 
    int n = sscanf(derniereparenthese + 1,
     " %c %d %*d %*d %*d %*d %*u %*u %*u %*u %*u"" %llu %llu %*d %*d %*d %*d %*d %*d %llu",
    &p->etat, &p->ppid, &p->utime, &p->stime, &p->starttime);
    return n == 5 ? 0 : -1;
}
 
//Lit le propriétaire et la mémoire dans /proc/[pid]/status 
static int lire_status(process_info_t *p)
{
    char chemin[256], ligne[256];
    int uid_trouve = 0;
 
    snprintf(chemin, sizeof(chemin), "/proc/%d/status", p->pid);
    FILE *f = fopen(chemin, "r");
    if (f == NULL)
        return -1;
 
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (sscanf(ligne, "Uid: %u", &p->uid) == 1)
            uid_trouve = 1;
        // absente pour les threads du noyau : la mémoire reste à 0 
        sscanf(ligne, "VmRSS: %lu", &p->memoire_ko);
    }
    fclose(f);
 
    
    return uid_trouve ? 0 : -1;
}
 
// Durée = uptime de la machine - moment du lancement
static void calculer_duree(process_info_t *p)
{
    double uptime = 0;
    FILE *f = fopen("/proc/uptime", "r");
    if (f == NULL)
        return;
    if (fscanf(f, "%lf", &uptime) == 1) {
        double lancement = (double)p->starttime / (double)sysconf(_SC_CLK_TCK);
        if (uptime > lancement)
            p->duree_s = (unsigned long long)(uptime - lancement);
    }
    fclose(f);
}
 
int process_read(int pid, process_info_t *p)
{
    memset(p, 0, sizeof(*p));
    p->pid = pid;
    if (pid <= 0 || lire_stat(p) != 0 || lire_status(p) != 0)
        return -1;
    calculer_duree(p);
    return 0;
}
 
void process_calculer_cpu(const process_info_t avant[], int n_avant,
    process_info_t apres[], int n_apres, double secondes)
{
    if (apres == NULL)
        return;

    double ticks = (double)sysconf(_SC_CLK_TCK);

    for (int i = 0; i < n_apres; i++) {
        apres[i].cpu_pourcent = 0;
        if (avant == NULL || secondes <= 0 || ticks <= 0)
            continue;

        for (int j = 0; j < n_avant; j++) {
            // même PID et même lancement = même processus
            if (avant[j].pid != apres[i].pid ||
                avant[j].starttime != apres[i].starttime)
                continue;

            unsigned long long t_avant = avant[j].utime + avant[j].stime;
            unsigned long long t_apres = apres[i].utime + apres[i].stime;
            // évite le débordement si les compteurs reculent
            if (t_apres >= t_avant)
                apres[i].cpu_pourcent =
                    100.0 * (double)(t_apres - t_avant) / ticks / secondes;
            break;
        }
    }
}
 
// parcours de /proc 
int process_collect(process_info_t tab[], int max)
{
    DIR *dir;
    struct dirent *entry;
 
    dir = opendir("/proc");
    if (dir == NULL) {
        perror("opendir");
        return -1;
    }
 
    int total = 0;
    //readdir renvoie NULL à la fin ET en cas d'erreur : errno les distingue 
    errno = 0;
    while (total < max && (entry = readdir(dir)) != NULL) {
        int est_numerique = 1;
        for (int i = 0; entry->d_name[i] != '\0'; i++) {
            if (!isdigit((unsigned char)entry->d_name[i])) {
                est_numerique = 0;
                break;
            }
        }
 
        if (est_numerique == 1) {
            int pid = atoi(entry->d_name);
            process_info_t p;
            if (pid > 0 && process_read(pid, &p) == 0)
                tab[total++] = p;
        }
        errno = 0;
    }
 
    if (total == max)
        fprintf(stderr, "Attention : tableau plein, liste peut-être incomplète\n");
    else if (errno != 0) {
        perror("readdir");
        total = -1;
    }
 
    closedir(dir);
    return total;
}
 