#ifndef LINUX_MONITOR_COLLECTORS_SYSTEM_H
#define LINUX_MONITOR_COLLECTORS_SYSTEM_H

typedef struct SystemInfo
{
    char* systemName;
    char* systemVersion;
    char* kernelVersion;
}SystemInfo;

typedef struct SystemLoad 
{
    double uptime;  //en secondes
    double load1;   //load average 1 minute
    double load5;   //load average 5 minutes
    double load15;  //load average 15 minutes
}SystemLoad;

char* getSystemName();
char* getSystemVersion(); 
char* getKernelVersion();

int getSystemLoad(SystemLoad* systemLoad); //Get system load informations

int getSystemAllInfo(SystemInfo* systemInfo); //Get all system informations
#endif // LINUX_MONITOR_COLLECTORS_SYSTEM_H 