#ifndef LINUX_MONITOR_COLLECTORS_CPU_H
#define LINUX_MONITOR_COLLECTORS_CPU_H

#include <stdbool.h>    // bool
#include <stdint.h>     // uint64_t

// CPU collector declarations

typedef struct CpuStat 
{
    uint64_t user;
    uint64_t nice;
    uint64_t system;
    uint64_t idle;
    uint64_t iowait;
    uint64_t irq;
    uint64_t softirq;
    uint64_t steal;
    uint64_t guest;
    uint64_t guest_nice;

} CpuStat;


// CPU informations
char* getCpuName();

unsigned int getCpuCores(); //physic core
unsigned int getCpuThreads(); //logic core
float getCpuBaseFrequency();
bool isVirtualizationSupported();
unsigned int levelOfCache();
float memoryOfCache();
unsigned int getCpuProcessCount();
unsigned int getCpuSocketCount();

// CPU usage
int  getCpuConstant(CpuStat* cpuStat);

#endif // LINUX_MONITOR_COLLECTORS_CPU_H