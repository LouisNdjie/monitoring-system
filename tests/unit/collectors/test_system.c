#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/system.h"

int main(void)
{
    char* systemName = getSystemName();
    char* systemVersion = getSystemVersion();

    if (systemName != NULL && systemVersion != NULL)
    {
        printf("System Name: %s\n", systemName);
        printf("System Version: %s\n", systemVersion);

        free(systemName); // Free the allocated memory for system name
        free(systemVersion); // Free the allocated memory for system version
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve system information.\n");
    return EXIT_FAILURE;
}