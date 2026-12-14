#ifndef LINUX_MONITOR_ENGINE_METRICS_ENGINE_H
#define LINUX_MONITOR_ENGINE_METRICS_ENGINE_H

#include <stdbool.h>

#include "../core/metrics.h"
#include "../collectors/cpu.h"

/*
 * Initializes the Metrics Engine.
 */

void metricsEngineInit();

/*
 * Calculates CPU metrics using two successive CPU samples.
 */
int calculateCpuMetrics(const CpuStat *previous, const CpuStat *current, CpuMetrics *metrics);

/*
 * Indicates whether the Metrics Engine has valid initial samples.
 */

bool metricsEngineIsReady();

#endif // LINUX_MONITOR_ENGINE_METRICS_ENGINE_H
