#include "../../include/linux_monitor/collectors/system.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>     // size_t
#include <sys/utsname.h>

// Implementation for getting system name
char* getSystemName(){
    FILE* systemFileInfo = fopen("/etc/os-release", "r"); //Open the file /etc/os-release which contains system informations in read mode

    if(systemFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /etc/os-release");
        return NULL;
    }

    char* systemName = NULL;

    char* line = NULL;
    size_t length = 0;

    while(getline(&line, &length, systemFileInfo) != -1)
    {
        if(strncmp(line, "PRETTY_NAME=", 12) == 0)
        {
            char* separator = strchr(line, '=');
            if (separator != NULL)
            {
                separator += 1; //Move separator pointer to the start of the system name (skip "=")
                size_t nameLength = strlen(separator);
                if (nameLength > 0 && separator[nameLength - 1] == '\n') {
                    separator[nameLength - 1] = '\0'; // Remove the newline character at the end of the system name
                }
                systemName = malloc(strlen(separator) + 1); //Allocate memory for the system name
                if (systemName != NULL)
                {
                    strcpy(systemName, separator); //Copy the system name to the allocated memory
                }
            }
            break; //Exit the loop after finding the system name
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(systemFileInfo);
    return systemName;
}

// Implementation for getting system version
char* getSystemVersion(){
    FILE* systemFileInfo = fopen("/etc/os-release", "r"); //Open the file /etc/os-release which contains system informations in read mode

    if(systemFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /etc/os-release");
        return NULL;
    }

    char* systemVersion = NULL;
    char* line = NULL;
    size_t length = 0;

    while(getline(&line, &length, systemFileInfo) != -1)
    {
        if(strncmp(line, "VERSION=", 8) == 0)
        {
            char* separator = strchr(line, '=');
            if (separator != NULL)
            {
                separator += 1; //Move separator pointer to the start of the system version (skip "=")
                size_t versionLength = strlen(separator);
                if (versionLength > 0 && separator[versionLength - 1] == '\n') {
                    separator[versionLength - 1] = '\0'; // Remove the newline character at the end of the system version
                }
                systemVersion = malloc(strlen(separator) + 1); //Allocate memory for the system version
                if (systemVersion != NULL)
                {
                    strcpy(systemVersion, separator); //Copy the system version to the allocated memory
                }
            }
            break; //Exit the loop after finding the system version
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(systemFileInfo);
    return systemVersion;
}

// Implementation for getting kernel version
char* getKernelVersion()
{
    struct utsname systemInfo;
    if (uname(&systemInfo) == -1) //Get the system information using uname
    {
        perror("Failed to get system information");
        return NULL;
    }

    size_t versionLength = strlen(systemInfo.release);
    char* kernelVersion = malloc(versionLength + 1); //Allocate memory for the kernel

    if(kernelVersion == NULL) //Check if the memory was allocated successfully
    {
        perror("Failed to allocate memory for kernel version");
        return NULL;
    }

    memcpy(kernelVersion, systemInfo.release, versionLength + 1); //Copy the kernel version to the allocated memory

    return kernelVersion;

}

// Implementation for getting all system information
int getSystemAllInfo(SystemInfo* systemInfo){
    systemInfo->systemName = getSystemName();
    systemInfo->systemVersion = getSystemVersion();
    systemInfo->kernelVersion = getKernelVersion();

    if(systemInfo->systemName == NULL || systemInfo->systemVersion == NULL || systemInfo->kernelVersion == NULL)
    {
        fprintf(stderr, "Failed to retrieve all system information\n");
        return -1;
    }

    return 0; //Return success
}

// Implementation for getting system load information 
int getSystemLoad(SystemLoad* systemLoad) {

    if(systemLoad == NULL) { //Check if the pointer is NULL
        fprintf(stderr, "Invalid argument: systemLoad is NULL\n");
        return -1;
    }
    
    FILE* loadavgFile = fopen("/proc/loadavg", "r"); //Open the file /proc/loadavg which contains system load informations in read mode

    if (loadavgFile == NULL) { //Check if the file was opened successfully
        perror("Failed to open /proc/loadavg");
        return -1;
    }

    int result = fscanf(loadavgFile, "%lf %lf %lf %*s %*s", &systemLoad->load1, &systemLoad->load5, &systemLoad->load15);
    fclose(loadavgFile);

    if (result != 3) { //Check if the values were read successfully
        fprintf(stderr, "Failed to read system load information\n");
        return -1;
    }

    FILE* uptimeFile = fopen("/proc/uptime", "r"); //Open the file /proc/uptime which contains system uptime informations in read mode

    if (uptimeFile == NULL) { //Check if the file was opened successfully
        perror("Failed to open /proc/uptime");
        return -1;
    }

    result = fscanf(uptimeFile, "%lf", &systemLoad->uptime);
    fclose(uptimeFile);

    if (result != 1) { //Check if the value was read successfully
        fprintf(stderr, "Failed to read system uptime information\n");
        return -1;
    }



    return 0; //Return success
}