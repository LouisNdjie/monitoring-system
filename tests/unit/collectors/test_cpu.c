#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/cpu.h"

int main(void)
{
    char* cpuName = getCpuName();
    unsigned int cpuCores = getCpuCores();
    unsigned int cpuThreads = getCpuThreads();
    float cpuFrequency = getCpuBaseFrequency();

    if (cpuName != NULL && cpuCores > 0 && cpuThreads > 0 && cpuFrequency > 0.0f)
    {
        printf("CPU Name: %s\n", cpuName);
        printf("CPU Cores: %u\n", cpuCores);
        printf("CPU Threads: %u\n", cpuThreads);
        printf("CPU Frequency: %.2f MHz\n", cpuFrequency);
        free(cpuName); // Free the allocated memory for CPU name
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve CPU information.\n");
    return EXIT_FAILURE;
}