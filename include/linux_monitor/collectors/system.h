#ifndef LINUX_MONITOR_COLLECTORS_SYSTEM_H
#define LINUX_MONITOR_COLLECTORS_SYSTEM_H

typedef struct SystemInfo
{
    char* systemName;
    char* systemVersion;
    char* kernelVersion;
}SystemInfo;

char* getSystemName();
char* getSystemVersion(); 
char* getKernelVersion();

int getSystemAllInfo(SystemInfo* systemInfo); //Get all system informations
#endif // LINUX_MONITOR_COLLECTORS_SYSTEM_H 