#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/system.h"

int main(void)
{
    char* systemName = getSystemName();
    char* systemVersion = getSystemVersion();
    char* kernelVersion = getKernelVersion();

    if (systemName != NULL && systemVersion != NULL && kernelVersion != NULL)
    {
        printf("System Name: %s\n", systemName);
        printf("System Version: %s\n", systemVersion);
        printf("Kernel Version: %s\n", kernelVersion);

        free(systemName); // Free the allocated memory for system name
        free(systemVersion); // Free the allocated memory for system version
        free(kernelVersion); // Free the allocated memory for kernel version
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve system information.\n");
    return EXIT_FAILURE;
}