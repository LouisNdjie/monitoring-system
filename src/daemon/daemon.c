#include "../../include/linux_monitor/daemon/daemon.h"

#include<stddef.h>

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

void daemonDestroy(Daemon *daemon)
{
    if (daemon != NULL)
        sharedMetricsDestroy(&daemon->shared);
}
