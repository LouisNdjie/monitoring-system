#include "../../include/linux_monitor/collectors/cpu.h"

#include <stdio.h>      // fopen, fgets, getline, fclose, FILE
#include <stdlib.h>     // malloc, free, strtoull
#include <string.h>     // strcmp, strncmp, strlen, strtok
#include <stddef.h>     // size_t
#include <errno.h>      // errno
#include <unistd.h>     // sysconf
#include <ctype.h>      // isdigit
#include <inttypes.h>    // PRIu64
#include <dirent.h>     // opendir, readdir, closedir
#include <limits.h>     // limites des types

// Implementation for getting CPU name
char* getCpuName(){
    FILE * cpuFileInfo = fopen("/proc/cpuinfo", "r"); //Open the file /proc/cpuinfo which contains CPU informations in read mode

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /proc/cpuinfo");
        return NULL;
    }
    char* cpuName = NULL;

    char* line = NULL;
    size_t lenght = 0;

    while(getline(&line, &lenght, cpuFileInfo) != -1)
    {
        if(strncmp(line, "model name", 10) == 0)
        {
            char* seperator = strchr(line, ':');
            if (seperator != NULL)
            {
                seperator += 2; //Move separator pointer to the start of the CPU name (skip ": ")
                cpuName = malloc(strlen(seperator) + 1); //Allocate memory for the CPU name
                if (cpuName != NULL)
                {
                    strcpy(cpuName, seperator); //Copy the CPU name to the allocated memory
                    cpuName[strcspn(cpuName, "\n")] = 0; //Remove the newline character at the end of the CPU name
                }
            }
            break; //Exit the loop after finding the CPU name
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(cpuFileInfo);
    return cpuName;
}

// Implementation for getting CPU cores count
unsigned int getCpuCores(){
    FILE* cpuFileInfo = fopen("/proc/cpuinfo", "r"); //Open the file /proc/cpuinfo which contains CPU informations in read mode

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /proc/cpuinfo");
        return 0;
    }

    unsigned int cpuCores = 0;

    char* line = NULL;
    size_t lenght = 0;

    while(getline(&line, &lenght, cpuFileInfo) != -1)
    {
        if(strncmp(line, "cpu cores", 9) == 0)
        {
            char* seperator = strchr(line, ':');
            if (seperator != NULL)
            {
                seperator += 2; //Move separator pointer to the start of the CPU cores count (skip ": ")
                cpuCores = strtoul(seperator, NULL, 10); //Convert the string to an unsigned integer
            }
            break; //Exit the loop after finding the CPU cores count
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(cpuFileInfo);
    return cpuCores;
}

// Implementation for getting CPU threads count
unsigned int getCpuThreads(){
    long numThreads = sysconf(_SC_NPROCESSORS_ONLN); //Get the number of online processors (threads)
    
    if (numThreads == -1) {
        perror("Failed to get number of CPU threads");
        return 0;
    }else if (numThreads < 0) {
        fprintf(stderr, "Invalid number of CPU threads: %ld\n", numThreads);
        return 0;
    }

    return (unsigned int)numThreads;

}

// Implementation for getting CPU frequency
float getCpuBaseFrequency(){
    FILE* cpuFileInfo = fopen("/proc/cpuinfo", "r"); //Open the file /proc/cpuinfo which contains CPU informations in read mode

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /proc/cpuinfo");
        return 0.0f;
    }

    float cpuFrequency = 0.0f;
    char* line = NULL;
    size_t lenght = 0;

    while(getline(&line, &lenght, cpuFileInfo) != -1)
    {
        if(strncmp(line, "cpu MHz", 7) == 0)
        {
            char* seperator = strchr(line, ':');
            if (seperator != NULL)
            {
                seperator += 2; //Move separator pointer to the start of the CPU frequency (skip ": ")
                cpuFrequency = strtof(seperator, NULL); //Convert the string to a float
            }
            break; //Exit the loop after finding the CPU frequency
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(cpuFileInfo);
    return cpuFrequency;
}
// Implementation for checking if virtualization is supported
bool isVirtualizationSupported(){
    FILE* cpuFileInfo = fopen("/proc/cpuinfo", "r"); //Open the file /proc/cpuinfo which contains CPU informations in read mode

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /proc/cpuinfo");
        return false;
    }

    bool virtualizationSupported = false;
    char* line = NULL;
    size_t lenght = 0;

    while(getline(&line, &lenght, cpuFileInfo) != -1)
    {
        if(strncmp(line, "flags", 5) == 0)
        {
            if(strstr(line, "vmx") != NULL || strstr(line, "svm") != NULL) //Check for Intel (vmx) or AMD (svm) virtualization support
            {
                virtualizationSupported = true;
            }
            break; //Exit the loop after finding the flags
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(cpuFileInfo);
    return virtualizationSupported;
}

// Implementation for getting the level of cache
unsigned int levelOfCache(){
    FILE* cpuFileInfo = fopen("/sys/devices/system/cpu/cpu0/cache/index0/level", "r"); //Open the file which contains the cache level information

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open cache level file");
        return 0;
    }

    unsigned int cacheLevel = 0;
    if(fscanf(cpuFileInfo, "%u", &cacheLevel) != 1) //Read the cache level from the file
    {
        perror("Failed to read cache level");
        fclose(cpuFileInfo);
        return 0;
    }

    fclose(cpuFileInfo);
    return cacheLevel;
}

// Implementation for getting the memory of cache
float memoryOfCache(){
    FILE* cpuFileInfo = fopen("/sys/devices/system/cpu/cpu0/cache/index0/size", "r"); //Open the file which contains the cache size information

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open cache size file");
        return 0.0f;
    }

    float cacheSize = 0.0f;
    if(fscanf(cpuFileInfo, "%f", &cacheSize) != 1) //Read the cache size from the file
    {
        perror("Failed to read cache size");
        fclose(cpuFileInfo);
        return 0.0f;
    }

    fclose(cpuFileInfo);
    return cacheSize;
}

// Implementation for getting the number of processes running on the CPU
unsigned int getCpuProcessCount()
{
    DIR* procDir = opendir("/proc"); //Open the /proc directory which contains information about running processes

    if(procDir == NULL){ //Check if the directory was opened successfully
        perror("Failed to open /proc directory");
        return 0;
    }

    unsigned int processCount = 0;
    struct dirent* entry;

    while((entry = readdir(procDir)) != NULL) //Read each entry in the /proc directory
    {
        if(entry->d_type == DT_DIR) //Check if the entry is a directory
        {
            const char* dirName = entry->d_name;
            bool isNumeric = true;

            for(size_t i = 0; i < strlen(dirName); ++i) //Check if the directory name is numeric (indicating a process ID)
            {
                if(!isdigit(dirName[i]))
                {
                    isNumeric = false;
                    break;
                }
            }

            if(isNumeric) //If the directory name is numeric, increment the process count
            {
                ++processCount;
            }
        }
    }

    closedir(procDir); //Close the /proc directory
    return processCount; //Return the total number of processes
}
// Implementation for getting the number of CPU sockets
unsigned int getCpuSocketCount(){
    FILE* cpuFileInfo = fopen("/proc/cpuinfo", "r"); //Open the file /proc/cpuinfo which contains CPU informations in read mode

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /proc/cpuinfo");
        return 0;
    }

    unsigned int socketCount = 0;
    char* line = NULL;
    size_t lenght = 0;

    while(getline(&line, &lenght, cpuFileInfo) != -1)
    {
        if(strncmp(line, "physical id", 11) == 0)
        {
            char* seperator = strchr(line, ':');
            if (seperator != NULL)
            {
                seperator += 2; //Move separator pointer to the start of the physical id (skip ": ")
                unsigned int physicalId = strtoul(seperator, NULL, 10); //Convert the string to an unsigned integer
                if(physicalId + 1 > socketCount) //Update the socket count if a new physical id is found
                {
                    socketCount = physicalId + 1;
                }
            }
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(cpuFileInfo);
    return socketCount;
}

// Implementation for getting CPU constant usage statistics
int getCpuConstant(CpuStat* cpuStat){
    FILE* cpuFileInfo = fopen("/proc/stat", "r"); //Open the file /proc/stat which contains CPU usage statistics in read mode

    if(cpuFileInfo == NULL){ //Check if the file was opened successfully
        perror("Failed to open /proc/stat");
        return -1;
    }

    char* line = NULL;
    size_t lenght = 0;

    while(getline(&line, &lenght, cpuFileInfo) != -1)
    {
        if(strncmp(line, "cpu ", 4) == 0) //Check for the line starting with "cpu "
        {
            sscanf(line, "cpu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu",
                   &cpuStat->user,
                   &cpuStat->nice,
                   &cpuStat->system,
                   &cpuStat->idle,
                   &cpuStat->iowait,
                   &cpuStat->irq,
                   &cpuStat->softirq,
                   &cpuStat->steal,
                   &cpuStat->guest,
                   &cpuStat->guest_nice);
            break; //Exit the loop after reading the CPU statistics
        }
    }
    free(line); //Free the memory allocated for the line buffer
    fclose(cpuFileInfo);
    return 0; //Return success
}

// Implementation for getting all CPU information

int getCpuAllInfo(CpuInfo* cpuInfo){

    cpuInfo->name = getCpuName();
    cpuInfo->cores = getCpuCores();
    cpuInfo->threads = getCpuThreads();
    cpuInfo->baseFrequency = getCpuBaseFrequency();
    cpuInfo->virtualizationSupported = isVirtualizationSupported();
    cpuInfo->cacheLevel = levelOfCache();
    cpuInfo->cacheMemory = memoryOfCache();
    cpuInfo->processCount = getCpuProcessCount();
    cpuInfo->socketCount = getCpuSocketCount();

    if(getCpuConstant(&cpuInfo->cpuStat) != 0){
        return -1; // Return error if getting CPU constant usage statistics fails
    }

    if(cpuInfo == NULL){
        return -1; // Return error if cpuInfo is NULL
    }

    return 0; // Return success
}

// Implementation for getting CPU usage statistics for each core
// Statistiques CPU de chaque coeur
int getCpuCoreStats(CpuStat* stats, size_t maxCores, size_t* count)
{
    if (stats == NULL || count == NULL || maxCores == 0)
    {
        return -1;
    }

    *count = 0;

    FILE* statFile = fopen("/proc/stat", "r");
    if (statFile == NULL)
    {
        perror("Failed to open /proc/stat");
        return -1;
    }

    char* line = NULL;
    size_t length = 0;
    size_t coreCount = 0;
    int status = 0;

    while (coreCount < maxCores && getline(&line, &length, statFile) != -1)
    {
        // Seules les lignes "cpuN" concernent un coeur
        if (strncmp(line, "cpu", 3) != 0 || !isdigit((unsigned char)line[3]))
        {
            continue;
        }

        CpuStat core = {0};
        int fields = sscanf(line,
            "cpu%*u %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64
            " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64,
            &core.user, &core.nice, &core.system, &core.idle, &core.iowait,
            &core.irq, &core.softirq, &core.steal, &core.guest, &core.guest_nice);

        if (fields < 8)
        {
            status = -1;
            break;
        }

        stats[coreCount++] = core;
    }

    free(line);
    fclose(statFile);

    if (status != 0 || coreCount == 0)
    {
        return -1;
    }

    *count = coreCount;
    return 0;
}