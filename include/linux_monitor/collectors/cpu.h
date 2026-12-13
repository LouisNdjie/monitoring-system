#ifndef LINUX_MONITOR_COLLECTORS_CPU_H
#define LINUX_MONITOR_COLLECTORS_CPU_H

#include <stdbool.h>    // bool

// CPU collector declarations

char* getCpuName();

unsigned int getCpuCores(); //physic core
unsigned int getCpuThreads(); //logic core
float getCpuBaseFrequency();
bool isVirtualizationSupported();
unsigned int levelOfCache();
float memoryOfCache(unsigned int level);
unsigned int getCpuProcessCount();
unsigned int getCpuSocketCount();
unsigned int getCpuBaseFrequency();

#endif // LINUX_MONITOR_COLLECTORS_CPU_H