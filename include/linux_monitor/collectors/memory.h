
#ifndef LINUX_MONITOR_COLLECTORS_MEMORY_H
#define LINUX_MONITOR_COLLECTORS_MEMORY_H

#include <stdint.h>

// Structure contenant les informations sur la RAM
typedef struct MemoryInfo
{
    uint64_t total;      // RAM totale en kB
    uint64_t free;       // RAM libre en kB
    uint64_t available;  // RAM disponible en kB
    uint64_t used;       // RAM utilisée en kB
    uint64_t swapFree;   // Swap libre en kB
    uint64_t swapUsed;   // Swap utilisée en kB
    uint64_t swapTotal;  // Swap total en kB


} MemoryInfo;

// Récupère toutes les informations sur la mémoire RAM
int getMemoryAllInfo(MemoryInfo* memoryInfo);

#endif // LINUX_MONITOR_COLLECTORS_MEMORY_H
