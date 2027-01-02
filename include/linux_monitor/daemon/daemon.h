#ifndef LINUX_MONITOR_DAEMON_H
#define LINUX_MONITOR_DAEMON_H

#include "../engine/metrics_engine.h"
#include "../collectors/memory.h"
#include "../collectors/process.h"

#define MAX_PROCESSES 4096

typedef struct Sample {
    CpuStat cpuStat;
    CpuStat cores[MAX_CPU_CORES];
    size_t coreCount;
    MemoryInfo memoryInfo;
    process_info_t processes[MAX_PROCESSES];
    int processCount;
}Sample;

typedef struct Daemon {
    MetricsEngine engine;
    SharedMetrics shared;
    unsigned int intervalSeconds;
} Daemon;

int  daemonInit(Daemon *daemon, unsigned int intervalSeconds);
void daemonDestroy(Daemon *daemon);
int daemonCollect(Sample* sample);
int daemonRun(Daemon *daemon, Sample* sample, unsigned int iterations);

#endif