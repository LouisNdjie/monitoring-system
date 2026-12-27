
#include "../../include/linux_monitor/collectors/memory.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Récupération des informations RAM depuis /proc/meminfo
int getMemoryAllInfo(MemoryInfo* memoryInfo)
{
    // Vérifier que le pointeur est valide
    if (memoryInfo == NULL)
    {
        return -1;
    }

    // Ouvrir le fichier contenant les statistiques mémoire
    FILE* memoryFile = fopen("/proc/meminfo", "r");

    if (memoryFile == NULL)
    {
        perror("Failed to open /proc/meminfo");
        return -1;
    }

    char* line = NULL;
    size_t length = 0;

    // Indicateurs permettant de vérifier les champs trouvés
    int foundTotal = 0;
    int foundFree = 0;
    int foundAvailable = 0;
    int foundSwapFree = 0;
    int foundSwapTotal = 0;

    // Initialiser les valeurs
    memoryInfo->total = 0;
    memoryInfo->free = 0;
    memoryInfo->available = 0;
    memoryInfo->used = 0;
    memoryInfo->swapFree = 0;
    memoryInfo->swapUsed = 0;
    memoryInfo->swapTotal = 0;

    // Lire le fichier ligne par ligne
    while (getline(&line, &length, memoryFile) != -1)
    {
        unsigned long long value;
        char* separator = strchr(line, ':');

        if (separator == NULL)
        {
            continue;
        }

        // Convertir la valeur numérique située après les deux-points
        errno = 0;
        value = strtoull(separator + 1, NULL, 10);

        if (errno != 0)
        {
            continue;
        }

        // Identifier les champs importants
        if (strncmp(line, "MemTotal:", 9) == 0)
        {
            memoryInfo->total = (uint64_t)value;
            foundTotal = 1;
        }
        else if (strncmp(line, "MemFree:", 8) == 0)
        {
            memoryInfo->free = (uint64_t)value;
            foundFree = 1;
        }
        else if (strncmp(line, "MemAvailable:", 13) == 0)
        {
            memoryInfo->available = (uint64_t)value;
            foundAvailable = 1;
        }
        else if (strncmp(line, "SwapFree:", 9) == 0)
        {
            memoryInfo->swapFree = (uint64_t)value;
            foundSwapFree = 1;
        }
        else if (strncmp(line, "SwapTotal:", 10) == 0)
        {
            memoryInfo->swapTotal = (uint64_t)value;
            foundSwapTotal = 1;
        }
    }

    // Libérer les ressources
    free(line);
    fclose(memoryFile);

    // Vérifier que toutes les informations nécessaires ont été trouvées
    if (!foundTotal || !foundFree || !foundAvailable || !foundSwapFree || !foundSwapTotal)
    {
        return -1;
    }

    // Calculer la mémoire utilisée
    if (memoryInfo->available > memoryInfo->total)
    {
        return -1;
    }

    memoryInfo->used = memoryInfo->total - memoryInfo->available;
    
    if (memoryInfo->swapFree > memoryInfo->swapTotal)
    {
        return -1;
    }
    
    memoryInfo->swapUsed = memoryInfo->swapTotal - memoryInfo->swapFree;

    return 0;
}
