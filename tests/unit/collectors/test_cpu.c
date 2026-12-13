#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/cpu.h"

int main(void)
{
    char* cpuName = getCpuName();
    unsigned int cpuCores = getCpuCores();
    unsigned int cpuThreads = getCpuThreads();
    float cpuFrequency = getCpuBaseFrequency();
    bool virtualizationSupported = isVirtualizationSupported();
    unsigned int cacheLevel = levelOfCache();
    float cacheMemory = memoryOfCache();
    unsigned int processCount = getCpuProcessCount();
    unsigned int socketCount = getCpuSocketCount();
    CpuStat cpuStat;
    int value = getCpuConstant(&cpuStat);
    if (cpuName != NULL && cpuCores > 0 && cpuThreads > 0 && cpuFrequency > 0.0f && cacheLevel > 0 && cacheMemory > 0.0f 
    && processCount > 0 && socketCount > 0 && value == 0)
    {
        printf("CPU Name: %s\n", cpuName);
        printf("CPU Cores: %u\n", cpuCores);
        printf("CPU Threads: %u\n", cpuThreads);
        printf("CPU Frequency: %.2f MHz\n", cpuFrequency);
        printf("Virtualization Supported: %s\n", virtualizationSupported ? "Yes" : "No");
        printf("Cache Level: %u\n", cacheLevel);
        printf("Cache Memory: %.2f KB\n", cacheMemory);
        printf("Process Count: %u\n", processCount);
        printf("Socket Count: %u\n", socketCount);
        printf("CPU Usage Statistics:\n");
        printf("User: %lu\n", cpuStat.user);
        printf("Nice: %lu\n", cpuStat.nice);
        printf("System: %lu\n", cpuStat.system);
        printf("Idle: %lu\n", cpuStat.idle);
        printf("Iowait: %lu\n", cpuStat.iowait);
        printf("Irq: %lu\n", cpuStat.irq);
        printf("Softirq: %lu\n", cpuStat.softirq);
        printf("Steal: %lu\n", cpuStat.steal);
        printf("Guest: %lu\n", cpuStat.guest);
        printf("Guest Nice: %lu\n", cpuStat.guest_nice);
        free(cpuName); // Free the allocated memory for CPU name
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve CPU information.\n");
    return EXIT_FAILURE;
}