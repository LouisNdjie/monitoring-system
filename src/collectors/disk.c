#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <dirent.h>
#include <stdlib.h>

#include <sys/statvfs.h>

#include "../../include/linux_monitor/collectors/disk.h"

// Function to get disk information for a given path
int get_disk_info(const char *path, disk_info_t *info)
{
    struct statvfs disk;

    if (path == NULL || info == NULL) {
        return -1;
    }

    if (statvfs(path, &disk) != 0) {
        perror("Erreur lors de la lecture du disque");
        return -1;
    }

    info->total_bytes = (uint64_t)disk.f_blocks * disk.f_frsize;
    info->available_bytes = (uint64_t)disk.f_bavail * disk.f_frsize;
    info->used_bytes = (uint64_t)disk.f_blocks * disk.f_frsize
                     - (uint64_t)disk.f_bfree * disk.f_frsize;

    if (info->total_bytes > 0) {
        info->usage_percent =
            (float)info->used_bytes * 100.0f / (float)info->total_bytes;
    } else {
        info->usage_percent = 0.0f;
    }

    return 0;
}

// Implementation of get_disk_count and get_disk_info_by_index functions
unsigned int get_disk_count() {
    DIR *dir = opendir("/sys/block");
    if (dir == NULL) {
        perror("Erreur lors de l'ouverture de /sys/block");
        return 0;
    }

    unsigned int count = 0;
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        const char *n = entry->d_name;
        if (n[0] == '.') continue;                 // . et ..
        if (strncmp(n, "loop", 4) == 0) continue;  // périphériques loop (snaps)
        if (strncmp(n, "ram", 3) == 0) continue;   // disques RAM
        if (strncmp(n, "zram", 4) == 0) continue;  // swap compressé
        count++;
    }

    closedir(dir);
    return count;
}

// Implementation of get_disk_info_by_index function
int get_disk_info_by_index(unsigned int index, disk_info_t *info){
    if (info == NULL) {
        return -1;
    }

    DIR *dir = opendir("/sys/block");
    if (dir == NULL) {
        perror("Erreur lors de l'ouverture de /sys/block");
        return -1;
    }

    unsigned int count = 0;
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        const char *n = entry->d_name;
        if (n[0] == '.') continue;                 // . et ..
        if (strncmp(n, "loop", 4) == 0) continue;  // périphériques loop (snaps)
        if (strncmp(n, "ram", 3) == 0) continue;   // disques RAM
        if (strncmp(n, "zram", 4) == 0) continue;  // swap compressé

        if (count == index) {
            char* path = malloc(strlen("/dev/") + strlen(n) + 1);
            if (path == NULL) {
                closedir(dir);
                return -1;
            }
            snprintf(path, strlen("/dev/") + strlen(n) + 1, "/dev/%s", n);
            closedir(dir);
            int result = get_disk_info(path, info);
            free(path);
            return result;
        }
        count++;
    }

    closedir(dir);
    return -1; // Index out of range
}