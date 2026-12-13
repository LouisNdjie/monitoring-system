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

    if (cpuName != NULL && cpuCores > 0 && cpuThreads > 0 && cpuFrequency > 0.0f && cacheLevel > 0 && cacheMemory > 0.0f 
    && processCount > 0 && socketCount > 0)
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
        free(cpuName); // Free the allocated memory for CPU name
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve CPU information.\n");
    return EXIT_FAILURE;
}