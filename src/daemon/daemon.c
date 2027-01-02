#include "../../include/linux_monitor/daemon/daemon.h"

#include<stddef.h>
#include<unistd.h>
#include<stdio.h>

// Implementation for daemon init
int daemonInit(Daemon *daemon, unsigned int intervalSeconds)
{
    if (daemon == NULL || intervalSeconds == 0)
        return -1;

    // Préparer le moteur : aucun échantillon pour l'instant
    metricsEngineInit(&daemon->engine);

    // Créer le mutex des métriques partagées
    if (sharedMetricsInit(&daemon->shared) != 0)
        return -1;

    // Mémoriser l'intervalle de collecte
    daemon->intervalSeconds = intervalSeconds;
    return 0;
}

// Implementation for daemon destroy
void daemonDestroy(Daemon *daemon)
{
    if (daemon != NULL)
        sharedMetricsDestroy(&daemon->shared);
}

// Implementation for daemon run
int daemonCollect(Sample* sample){
    if (sample == NULL)
        return -1;

    // Collecter les métriques système
    if (getCpuConstant(&sample->cpuStat) != 0)
        return -1;

    if (getCpuCoreStats(sample->cores, MAX_CPU_CORES,&sample->coreCount) != 0)
        return -1;

    if (getMemoryAllInfo(&sample->memoryInfo) != 0)
        return -1;

    if ((sample->processCount = process_collect(sample->processes, MAX_PROCESSES)) < 0)
        return -1;

    return 0;
}

// Implementation for daemon run
int daemonRun(Daemon *daemon, Sample* sample, unsigned int iterations){
    if(daemon == NULL || sample == NULL || iterations == 0)
        return -1;

    for(unsigned int i = 0; iterations == 0 || i < iterations; i++){
        if(i > 0)
            sleep(daemon->intervalSeconds);

        // Collecter les métriques système
        if (daemonCollect(sample) != 0)
            return -1;

        printf("Coeurs : %zu | Memoire utilisee : %llu kB | Processus : %d\n",
               sample->coreCount,
               (unsigned long long)sample->memoryInfo.used,
               sample->processCount);

        fflush(stdout);
    }
         
    return 0;
}