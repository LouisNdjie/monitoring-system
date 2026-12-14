
#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/engine/metrics_engine.h"

int main(void)
{
    CpuStat previous = {
        .user = 1000,
        .nice = 100,
        .system = 500,
        .idle = 3000,
        .iowait = 100,
        .irq = 50,
        .softirq = 50,
        .steal = 0,
        .guest = 0,
        .guest_nice = 0
    };

    CpuStat current = {
        .user = 1200,
        .nice = 100,
        .system = 600,
        .idle = 3300,
        .iowait = 100,
        .irq = 50,
        .softirq = 50,
        .steal = 0,
        .guest = 0,
        .guest_nice = 0
    };

    CpuMetrics metrics;

    if (calculateCpuMetrics(&previous, &current, &metrics) != 0)
    {
        perror("CPU metrics calculation failed");
        return EXIT_FAILURE;
    }

    printf("CPU Usage: %.2f%%\n", metrics.usagePercent);

    return EXIT_SUCCESS;
}