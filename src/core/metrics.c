#include "../../include/linux_monitor/core/metrics.h"

#include <string.h>

int sharedMetricsInit(SharedMetrics *shared)
{
    if (shared == NULL)
        return -1;

    memset(&shared->data, 0, sizeof shared->data);
    return pthread_mutex_init(&shared->lock, NULL) == 0 ? 0 : -1;
}

int sharedMetricsWrite(SharedMetrics *shared, const SystemMetrics *source)
{
    if (shared == NULL || source == NULL)
        return -1;

    if (pthread_mutex_lock(&shared->lock) != 0)
        return -1;
    shared->data = *source;
    return pthread_mutex_unlock(&shared->lock) == 0 ? 0 : -1;
}

int sharedMetricsRead(SharedMetrics *shared, SystemMetrics *destination)
{
    if (shared == NULL || destination == NULL)
        return -1;

    if (pthread_mutex_lock(&shared->lock) != 0)
        return -1;
    *destination = shared->data;
    return pthread_mutex_unlock(&shared->lock) == 0 ? 0 : -1;
}

void sharedMetricsDestroy(SharedMetrics *shared)
{
    if (shared != NULL)
        pthread_mutex_destroy(&shared->lock);
}