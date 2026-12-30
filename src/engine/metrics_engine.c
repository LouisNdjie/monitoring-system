#include "../../include/linux_monitor/engine/metrics_engine.h"

#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static uint64_t getCpuTotal(const CpuStat *cpuStat) {
    return cpuStat->user 
            + cpuStat->nice 
            + cpuStat->system 
            + cpuStat->idle 
            + cpuStat->iowait 
            + cpuStat->irq 
            + cpuStat->softirq 
            + cpuStat->steal;
}

static uint64_t getCpuIdle(const CpuStat *cpuStat) {
    return cpuStat->idle + cpuStat->iowait;
}

// Initialization logic for the Metrics Engine (if needed)
void metricsEngineInit(MetricsEngine *engine) {
    if (engine == NULL) {
        return;
    }
    memset(engine, 0, sizeof(MetricsEngine));

}

bool metricsEngineIsReady(const MetricsEngine *engine) {   
    return engine != NULL && engine->hasPreviousCpuStat;
}

// Calculates CPU metrics using two successive CPU samples.
int calculateCpuMetrics(const CpuStat *previous, const CpuStat *current, CpuMetrics *metrics) {
    if (previous == NULL || current == NULL || metrics == NULL) {
        errno = EINVAL; // Set errno to indicate invalid argument
        return -1; // Return an error code for invalid arguments
    }

    // Get the total times for previous and current samples
    uint64_t prevTotal = getCpuTotal(previous);
    uint64_t currTotal = getCpuTotal(current);

    // Get the idle times for previous and current samples
    uint64_t prevIdle = getCpuIdle(previous);
    uint64_t currIdle = getCpuIdle(current);

    if(currTotal < prevTotal || currIdle < prevIdle) {
        errno = ERANGE; // Set errno to indicate invalid argument
        return -1; // Return an error code for invalid arguments
    }

    // Calculate the differences
    uint64_t totalDiff = currTotal - prevTotal;
    uint64_t idleDiff = currIdle - prevIdle;

    if (totalDiff == 0 || idleDiff > totalDiff) {
        errno = ERANGE; // Set errno to indicate invalid argument
        return -1; // Return an error code for invalid arguments
    }

    metrics->usagePercent = ((double)(totalDiff - idleDiff) / (double)(totalDiff)) * 100.0;

    return 0; // Return success
}

MetricsStatus metricsEngineUpdateCpu(MetricsEngine *engine, const CpuStat *current, CpuMetrics *metrics)
{
    if (engine == NULL || current == NULL || metrics == NULL)
        return METRICS_ERROR;

    metrics->valid = false;

    /*
     * First sample:
     * Store the initial CPU counters.
     */
    if (!engine->hasPreviousCpuStat)
    {
        engine->previousCpuStat = *current;
        engine->hasPreviousCpuStat = true;

        return METRICS_INITIALIZING;
    }

    /*
     * Calculate CPU usage using successive samples.
     */
    if (calculateCpuMetrics(&engine->previousCpuStat, current, metrics) != 0)
    {
        /*
         * Refresh the baseline to recover from
         * counter resets or inconsistent samples.
         */
        engine->previousCpuStat = *current;

        return METRICS_ERROR;
    }

    /*
     * Update the previous sample.
     */
    engine->previousCpuStat = *current;
    metrics->valid = true;

    return METRICS_SUCCESS;
}
// Implementation of metricsEngineUpdateCores
MetricsStatus metricsEngineUpdateCores(MetricsEngine *engine, const CpuStat *current, size_t count, CpuMetrics *metrics)
{
    if (engine == NULL || current == NULL || metrics == NULL || count == 0 || count > MAX_CPU_CORES)
        return METRICS_ERROR;

    /* Faux au premier appel, puisque previousCoreCount vaut 0. */
    bool comparable = (count == engine->previousCoreCount);

    for (size_t i = 0; i < count; i++)
    {
        metrics[i].usagePercent = 0.0;
        metrics[i].valid = comparable
            && calculateCpuMetrics(&engine->previousCoreStats[i], &current[i], &metrics[i]) == 0;
    }

    memcpy(engine->previousCoreStats, current, count * sizeof *current);
    engine->previousCoreCount = count;

    return comparable ? METRICS_SUCCESS : METRICS_INITIALIZING;
}