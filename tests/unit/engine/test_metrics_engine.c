
#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/engine/metrics_engine.h"

int main(void)
{
    MetricsEngine engine;
    CpuMetrics metrics;
    CpuStat stats;

    metricsEngineInit(&engine);

    /* First sample */
    stats = (CpuStat) {
        .user = 1000,
        .nice = 100,
        .system = 500,
        .idle = 3000,
        .iowait = 100,
        .irq = 50,
        .softirq = 50
    };

    MetricsStatus status =
        metricsEngineUpdateCpu(&engine, &stats, &metrics);

    printf("First sample: %d\n", status);

    /* Second sample */
    stats = (CpuStat) {
        .user = 1200,
        .nice = 100,
        .system = 600,
        .idle = 3300,
        .iowait = 100,
        .irq = 50,
        .softirq = 50
    };

    status = metricsEngineUpdateCpu(&engine, &stats, &metrics);

    if (status != METRICS_SUCCESS)
    {
        fprintf(stderr, "CPU metrics calculation failed.\n");
        return EXIT_FAILURE;
    }

    printf("CPU Usage: %.2f%%\n", metrics.usagePercent);

    return EXIT_SUCCESS;
}