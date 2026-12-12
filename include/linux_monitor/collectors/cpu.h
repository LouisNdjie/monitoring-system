#ifndef LINUX_MONITOR_COLLECTORS_CPU_H
#define LINUX_MONITOR_COLLECTORS_CPU_H

#include <stdbool.h>    // bool

// CPU collector declarations

char* getCpuName();

unsigned int getCpuCores();
unsigned int getCpuCoresCount();
unsigned int getCpuThreads();
float getCpuFrequency();
bool isVirtualizationSupported();
unsigned int levelOfCache();
float memoryOfCache(unsigned int level);
unsigned int getCpuProcessCount();
unsigned int getCpuSocketCount();
unsigned int getCpuBaseFrequency();

#endif // LINUX_MONITOR_COLLECTORS_CPU_H