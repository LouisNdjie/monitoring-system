#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/cpu.h"

int main(void)
{
    char* cpuName = getCpuName();
    if (cpuName != NULL)
    {
        printf("CPU Name: %s\n", cpuName);
        free(cpuName); // Free the allocated memory for CPU name
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve CPU name.\n");
    return EXIT_FAILURE;
}