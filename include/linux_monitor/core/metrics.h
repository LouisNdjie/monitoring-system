#ifndef LINUX_MONITOR_METRICS_ENGINE_H
#define LINUX_MONITOR_METRICS_ENGINE_H

#include <stdbool.h>

typedef struct CpuMetrics {
    
    double usagePercent;
    bool valid;

} CpuMetrics;

typedef struct SystemMetrics {
    
    CpuMetrics cpu;

} SystemMetrics;

#endif // LINUX_MONITOR_METRICS_ENGINE_H

