#include "../../include/linux_monitor/engine/metrics_engine.h"

#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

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
void metricsEngineInit() {

}

bool metricsEngineIsReady() {
    // For this example, we assume the engine is always ready after initialization.
    return true;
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