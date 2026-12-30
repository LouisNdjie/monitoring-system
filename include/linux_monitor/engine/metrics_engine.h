#ifndef LINUX_MONITOR_ENGINE_METRICS_ENGINE_H
#define LINUX_MONITOR_ENGINE_METRICS_ENGINE_H

#include <stdbool.h>
#include <stddef.h>

#include "../core/metrics.h"
#include "../collectors/cpu.h"

#define MAX_CPU_CORES 256

typedef struct MetricsEngine {
    CpuStat previousCpuStat;
    CpuStat previousCoreStats[MAX_CPU_CORES];
    size_t previousCoreCount;
    bool hasPreviousCpuStat;
}MetricsEngine;

typedef enum MetricsStatus{
    METRICS_SUCCESS = 0,
    METRICS_INITIALIZING = 1,
    METRICS_ERROR = -1
}MetricsStatus;

/*
* Initializes the calcule of CPU metrics per cores
*/
MetricsStatus metricsEngineUpdateCores(MetricsEngine *engine, const CpuStat *current, size_t count, CpuMetrics *metrics);

/*
 * Initializes the Metrics Engine.
 */

void metricsEngineInit(MetricsEngine *engine);

/*
 * Calculates CPU metrics using two successive CPU samples.
 */
int calculateCpuMetrics(const CpuStat *previous, const CpuStat *current, CpuMetrics *metrics);

/*
 * Indicates whether the Metrics Engine has valid initial samples.
 */

bool metricsEngineIsReady(const MetricsEngine *engine);

MetricsStatus metricsEngineUpdateCpu(MetricsEngine *engine, const CpuStat *current, CpuMetrics *metrics);

#endif // LINUX_MONITOR_ENGINE_METRICS_ENGINE_H
