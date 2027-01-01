#ifndef LINUX_MONITOR_DAEMON_H
#define LINUX_MONITOR_DAEMON_H

#include "../engine/metrics_engine.h"

typedef struct Daemon {
    MetricsEngine engine;
    SharedMetrics shared;
    unsigned int intervalSeconds;
} Daemon;

int  daemonInit(Daemon *daemon, unsigned int intervalSeconds);
void daemonDestroy(Daemon *daemon);

#endif