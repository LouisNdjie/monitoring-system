#include <stdio.h>
#include <stdlib.h>

#include "../../../include/linux_monitor/collectors/system.h"

int main(void)
{
    char* systemName = getSystemName();

    if (systemName != NULL)
    {
        printf("System Name: %s\n", systemName);

        free(systemName); // Free the allocated memory for system name
        return EXIT_SUCCESS;
    }

    printf("Failed to retrieve system information.\n");
    return EXIT_FAILURE;
}