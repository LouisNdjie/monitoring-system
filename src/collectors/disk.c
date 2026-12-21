#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>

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

static long read_long(const char *path) {
    FILE *f = fopen(path, "r");
    if (f == NULL) return -1;

    long v = -1;
    if (fscanf(f, "%ld", &v) != 1) v = -1;
    fclose(f);
    return v;
}

static int is_real_disk(const struct dirent *entry) {
    const char *n = entry->d_name;
    if (n[0] == '.') return 0;                  // . et ..
    if (strncmp(n, "loop", 4) == 0) return 0;   // périphériques loop (snaps)
    if (strncmp(n, "ram", 3) == 0) return 0;    // disques RAM
    if (strncmp(n, "zram", 4) == 0) return 0;   // swap compressé
    if (strncmp(n, "sr", 2) == 0) return 0;     // lecteurs optiques
    if (strncmp(n, "fd", 2) == 0) return 0;     // disquettes

    char path[300];

    // Pas de lien "device" => périphérique virtuel (dm, md, nbd...)
    snprintf(path, sizeof(path), "/sys/block/%s/device", n);
    if (access(path, F_OK) != 0) return 0;

    // Taille nulle => rien d'utilisable
    snprintf(path, sizeof(path), "/sys/block/%s/size", n);
    if (read_long(path) <= 0) return 0;

    return 1;
}

unsigned int get_disk_count(void) {
    struct dirent **list = NULL;
    int n = scandir("/sys/block", &list, is_real_disk, alphasort);
    if (n < 0) {
        perror("Erreur lors de l'ouverture de /sys/block");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        free(list[i]);
    }
    free(list);

    return (unsigned int) n;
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

// Implementation of get_disk_name_by_index function
char* get_disk_name_by_index(unsigned int index){
    DIR *dir = opendir("/sys/block");
    if (dir == NULL) {
        perror("Erreur lors de l'ouverture de /sys/block");
        return NULL;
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
            char* name = strdup(n);
            closedir(dir);
            return name;
        }
        count++;
    }

    closedir(dir);
    return NULL; // Index out of range
}