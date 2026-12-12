#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/cpu.h"

int main(void)
{
    char* cpuName = getCpuName();
    unsigned int cpuCores = getCpuCores();

    if (cpuName != NULL && cpuCores > 0)
    {
        printf("CPU Name: %s\n", cpuName);
        printf("CPU Cores: %u\n", cpuCores);
        free(cpuName); // Free the allocated memory for CPU name
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve CPU information.\n");
    return EXIT_FAILURE;
}