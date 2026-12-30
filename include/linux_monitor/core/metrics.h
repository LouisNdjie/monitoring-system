#ifndef LINUX_MONITOR_CORE_METRICS_H
#define LINUX_MONITOR_CORE_METRICS_H

#include <stdbool.h>
#include <stddef.h>
#include <pthread.h>

#define MAX_CPU_CORES 256

typedef struct CpuMetrics {
    
    double usagePercent;
    bool valid;

} CpuMetrics;

typedef struct SystemMetrics {
    
    CpuMetrics cpu;
    CpuMetrics cores[MAX_CPU_CORES];
    size_t coreCount;

} SystemMetrics;

// Partage des metriques entre les threads 

typedef struct SharedMetrics
{
    pthread_mutex_t lock;
    SystemMetrics data;
}SharedMetrics;

int  sharedMetricsInit(SharedMetrics *shared);
int  sharedMetricsWrite(SharedMetrics *shared, const SystemMetrics *source);
int  sharedMetricsRead(SharedMetrics *shared, SystemMetrics *destination);
void sharedMetricsDestroy(SharedMetrics *shared); 

#endif // LINUX_MONITOR_CORE_METRICS_H

