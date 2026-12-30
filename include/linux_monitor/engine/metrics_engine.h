#ifndef LINUX_MONITOR_ENGINE_METRICS_ENGINE_H
#define LINUX_MONITOR_ENGINE_METRICS_ENGINE_H

#include <stdbool.h>

#include "../core/metrics.h"
#include "../collectors/cpu.h"


typedef struct MetricsEngine {
    CpuStat previousCpuStat;
    bool hasPreviousCpuStat;
}MetricsEngine;

typedef enum MetricsStatus{
    METRICS_SUCCESS = 0,
    METRICS_INITIALIZING = 1,
    METRICS_ERROR = -1
}MetricsStatus;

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
