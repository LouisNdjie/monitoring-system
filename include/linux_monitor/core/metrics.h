#ifndef LINUX_MONITOR_METRICS_ENGINE_H
#define LINUX_MONITOR_METRICS_ENGINE_H

typedef struct CpuMetrics {
    
    double usagePercent;

} CpuMetrics;

typedef struct SystemMetrics {
    
    CpuMetrics cpu;

} SystemMetrics;

#endif // LINUX_MONITOR_METRICS_ENGINE_H

